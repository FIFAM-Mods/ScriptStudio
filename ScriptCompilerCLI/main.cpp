// ScriptCompilerCLI: compiles UCP scripts (.ucpsc) from the command line, the same way ScriptStudio does.
//
//   ScriptCompilerCLI -i <script> [-o <output>] [-f <fixture output>] [-i ...] [options]
//
// -o and -f apply to the -i before them. -i also accepts a folder, which compiles every .ucpsc in it,
// and then -o is a folder too.

#include "Compiler.h"
#include "Version.h"
#include "FifamReadWrite.h"
#include "Utils.h"
#define NOMINMAX
#include <Windows.h>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <optional>

namespace fs = std::filesystem;

// Written into the compiled script header, the same as ScriptStudio.
static wchar_t const *Version = SCRIPTSTUDIO_VERSION;

// ---------------------------------------------------------------------------------------------
// Console output (wide text for the console, UTF-8 when redirected to a file)
// ---------------------------------------------------------------------------------------------

static void Print(std::wstring const &text, bool error = false) {
    HANDLE handle = GetStdHandle(error ? STD_ERROR_HANDLE : STD_OUTPUT_HANDLE);
    DWORD mode = 0, written = 0;
    if (GetConsoleMode(handle, &mode))
        WriteConsoleW(handle, text.c_str(), (DWORD)text.size(), &written, nullptr);
    else {
        int size = WideCharToMultiByte(CP_UTF8, 0, text.c_str(), (int)text.size(), nullptr, 0, nullptr, nullptr);
        std::string bytes(size, '\0');
        WideCharToMultiByte(CP_UTF8, 0, text.c_str(), (int)text.size(), bytes.data(), size, nullptr, nullptr);
        WriteFile(handle, bytes.data(), (DWORD)bytes.size(), &written, nullptr);
    }
}

static void PrintError(std::wstring const &text) {
    Print(L"error: " + text + L"\n", true);
}

static void PrintUsage() {
    Print(
        L"ScriptCompilerCLI " + std::wstring(Version) + L" - compiles UCP scripts like ScriptStudio does\n"
        L"\n"
        L"Usage:\n"
        L"  ScriptCompilerCLI -i <script> [-o <output>] [-f <fixture>] [-i ...] [options]\n"
        L"\n"
        L"Per script (-o and -f apply to the -i before them):\n"
        L"  -i <path>       script to compile, or a folder to compile every .ucpsc in it\n"
        L"  -o <path>       compiled script (default: the script's name with .txt, next to it);\n"
        L"                  a folder when -i is a folder\n"
        L"  -f <path>       fixture file, for scripts that produce one\n"
        L"                  (default: the output's name with _fixture added)\n"
        L"\n"
        L"Options:\n"
        L"  -game <7-14>    game version (default 13)\n"
        L"  -universal      universal compiling mode (default: the default mode)\n"
        L"  -noucp          turn off UCP Patch mode (default: on)\n"
        L"  -checks <list>  which checks to run: comma-separated teams, names, matchdays, bonuses,\n"
        L"                  or all / none (default: teams,names,matchdays)\n"
        L"  -data <folder>  competition data folder (default: the data folder next to this program)\n"
        L"  -h              show this help\n"
        L"\n"
        L"Example:\n"
        L"  ScriptCompilerCLI -i \"ContinentalAfrica.ucpsc\" -o \"output\\Continental - Africa.txt\"\n"
        L"\n"
        L"Exit code: 0 when everything compiled, 1 when a script failed, 2 for wrong arguments.\n");
}

// ---------------------------------------------------------------------------------------------
// Text files, read and written the way ScriptStudio does
// ---------------------------------------------------------------------------------------------

static std::wstring Decode(std::string const &bytes, UINT codePage) {
    if (bytes.empty())
        return std::wstring();
    int size = MultiByteToWideChar(codePage, 0, bytes.data(), (int)bytes.size(), nullptr, 0);
    std::wstring text(size, L'\0');
    MultiByteToWideChar(codePage, 0, bytes.data(), (int)bytes.size(), text.data(), size);
    return text;
}

// Line breaks become \n and non-breaking spaces become spaces, as ScriptStudio's editor does.
static std::wstring NormalizeText(std::wstring const &text) {
    std::wstring result;
    result.reserve(text.size());
    for (size_t i = 0; i < text.size(); i++) {
        wchar_t c = text[i];
        if (c == L'\r') {
            if (i + 1 < text.size() && text[i + 1] == L'\n')
                i++;
            result += L'\n';
        }
        else if (c == 0x2029 || c == 0x2028)
            result += L'\n';
        else if (c == 0xA0)
            result += L' ';
        else
            result += c;
    }
    return result;
}

// Unicode scripts are recognized by their byte order mark; anything else is read in the system code page.
static bool ReadScript(fs::path const &path, std::wstring &text) {
    std::ifstream file(path, std::ios::binary);
    if (!file)
        return false;
    std::string bytes((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
    if (bytes.size() >= 3 && (unsigned char)bytes[0] == 0xEF && (unsigned char)bytes[1] == 0xBB && (unsigned char)bytes[2] == 0xBF)
        text = Decode(bytes.substr(3), CP_UTF8);
    else if (bytes.size() >= 2 && (unsigned char)bytes[0] == 0xFF && (unsigned char)bytes[1] == 0xFE)
        text.assign((wchar_t const *)(bytes.data() + 2), (bytes.size() - 2) / 2);
    else if (bytes.size() >= 2 && (unsigned char)bytes[0] == 0xFE && (unsigned char)bytes[1] == 0xFF) {
        text.clear();
        for (size_t i = 2; i + 1 < bytes.size(); i += 2)
            text += (wchar_t)(((unsigned char)bytes[i] << 8) | (unsigned char)bytes[i + 1]);
    }
    else
        text = Decode(bytes, CP_ACP);
    text = NormalizeText(text);
    return true;
}

// System code page with Windows line breaks: what ScriptStudio's QTextStream writes on Windows
// (it asks for a byte order mark, but Qt only writes one for Unicode encodings).
static bool WriteOutput(fs::path const &path, std::wstring const &text) {
    std::error_code ec;
    if (path.has_parent_path())
        fs::create_directories(path.parent_path(), ec);
    std::wstring crlf;
    for (wchar_t c : NormalizeText(text)) {
        if (c == L'\n')
            crlf += L"\r\n";
        else
            crlf += c;
    }
    std::string bytes;
    if (!crlf.empty()) {
        int size = WideCharToMultiByte(CP_ACP, 0, crlf.c_str(), (int)crlf.size(), nullptr, 0, nullptr, nullptr);
        bytes.resize(size);
        WideCharToMultiByte(CP_ACP, 0, crlf.c_str(), (int)crlf.size(), bytes.data(), size, nullptr, nullptr);
    }
    std::ofstream file(path, std::ios::binary | std::ios::trunc);
    if (!file)
        return false;
    file.write(bytes.data(), bytes.size());
    return (bool)file;
}

// ---------------------------------------------------------------------------------------------
// Competition data folder (the same files ScriptStudio reads from its data folder)
// ---------------------------------------------------------------------------------------------

static void ReadCompsData(fs::path const &dataPath, CompilerOptions &options) {
    std::error_code ec;
    if (!fs::is_directory(dataPath, ec))
        return;
    for (auto const &entry : fs::directory_iterator(dataPath, ec)) {
        if (!entry.is_regular_file() || Utils::ToLower(entry.path().extension().wstring()) != L".txt")
            continue;
        UInt compId = Utils::SafeConvertInt<UInt>(entry.path().filename().wstring(), true);
        if (compId == 0)
            continue;
        FifamReader reader(entry.path(), 14);
        if (!reader.Available())
            continue;
        while (!reader.IsEof()) {
            if (!reader.EmptyLine()) {
                auto savedPos = reader.GetPosition();
                String blockName;
                reader.ReadLine(blockName);
                reader.SetPosition(savedPos);
                if (blockName == L"name") {
                    auto ary = reader.ReadLineArray<String>();
                    if (ary.size() == 2)
                        options.compOptions[compId].name = ary[1];
                }
                else if (blockName == L"teams") {
                    auto ary = reader.ReadLineArray<String>();
                    for (UInt i = 1; i < ary.size(); i++)
                        options.compOptions[compId].teams.push_back(Utils::SafeConvertInt<UInt>(ary[i], true));
                }
                else if (blockName == L"attendance") {
                    auto ary = reader.ReadLineArray<UInt>();
                    if (ary.size() == 2)
                        options.compOptions[compId].attendanceMultiplier = ary[1];
                }
                else if (blockName == L"transfers") {
                    auto ary = reader.ReadLineArray<UInt>();
                    if (ary.size() == 2)
                        options.compOptions[compId].transfersMultiplier = ary[1];
                }
                else
                    reader.SkipLine();
            }
            else
                reader.SkipLine();
        }
    }
}

// ---------------------------------------------------------------------------------------------
// Compiling
// ---------------------------------------------------------------------------------------------

struct Job {
    fs::path input;
    std::optional<fs::path> output;
    std::optional<fs::path> fixture;
};

struct Settings {
    Int game = 13;
    Bool universal = false;
    Bool ucp = true;
    CompilerOptions options;
};

static fs::path FixturePathFor(fs::path const &output) {
    return output.parent_path() / (output.stem().wstring() + L"_fixture" + output.extension().wstring());
}

// Returns false when the script did not compile or a file could not be read or written.
static bool CompileScript(fs::path const &input, fs::path const &output, std::optional<fs::path> const &fixture, Settings const &settings) {
    std::wstring source;
    if (!ReadScript(input, source)) {
        PrintError(input.wstring() + L": unable to read the file");
        return false;
    }
    String out, outFixture, outData;
    Vector<CompDesc> comps;
    Vector<String> definitions;
    if (!ScriptEngine::Compile(source, out, outFixture, outData, comps, settings.game, settings.universal, settings.ucp, Version, settings.options, definitions)) {
        std::wstring message = NormalizeText(out);
        while (!message.empty() && message.back() == L'\n')
            message.pop_back();
        Utils::Replace(message, L"\n", L"\n  ");
        PrintError(input.wstring() + L":\n  " + message);
        return false;
    }
    if (!WriteOutput(output, out)) {
        PrintError(output.wstring() + L": unable to write the file");
        return false;
    }
    Print(input.wstring() + L" -> " + output.wstring() + L"\n");
    if (!outFixture.empty()) {
        fs::path fixturePath = fixture ? *fixture : FixturePathFor(output);
        if (!WriteOutput(fixturePath, outFixture)) {
            PrintError(fixturePath.wstring() + L": unable to write the file");
            return false;
        }
        Print(L"  fixture -> " + fixturePath.wstring() + L"\n");
    }
    else if (fixture)
        Print(L"  note: " + input.wstring() + L" has no fixture, so " + fixture->wstring() + L" was not written\n");
    return true;
}

static bool ParseChecks(std::wstring const &list, CompilerOptions &options) {
    options.checkTeams = options.checkNames = options.checkMatchdays = options.checkBonuses = false;
    for (auto const &item : Utils::Split(Utils::ToLower(list), L',')) {
        if (item == L"all")
            options.checkTeams = options.checkNames = options.checkMatchdays = options.checkBonuses = true;
        else if (item == L"none" || item.empty())
            continue;
        else if (item == L"teams")
            options.checkTeams = true;
        else if (item == L"names")
            options.checkNames = true;
        else if (item == L"matchdays")
            options.checkMatchdays = true;
        else if (item == L"bonuses")
            options.checkBonuses = true;
        else
            return false;
    }
    return true;
}

static fs::path ExeFolder() {
    wchar_t buffer[MAX_PATH] = {};
    GetModuleFileNameW(nullptr, buffer, MAX_PATH);
    return fs::path(buffer).parent_path();
}

int wmain(int argc, wchar_t *argv[]) {
    Settings settings;
    settings.options.checkTeams = true;
    settings.options.checkNames = true;
    settings.options.checkMatchdays = true;
    settings.options.checkBonuses = false;
    std::optional<fs::path> dataFolder;
    Vector<Job> jobs;

    if (argc < 2) {
        PrintUsage();
        return 2;
    }
    for (int a = 1; a < argc; a++) {
        std::wstring arg = argv[a];
        std::wstring const name = Utils::ToLower(arg);
        auto value = [&](std::wstring &out) {
            if (a + 1 >= argc) {
                PrintError(arg + L" needs a value");
                return false;
            }
            out = argv[++a];
            return true;
        };
        std::wstring v;
        if (name == L"-h" || name == L"-help" || name == L"-?" || name == L"/?") {
            PrintUsage();
            return 0;
        }
        else if (name == L"-i") {
            if (!value(v)) return 2;
            jobs.push_back({ fs::path(v) });
        }
        else if (name == L"-o" || name == L"-f") {
            if (!value(v)) return 2;
            if (jobs.empty()) {
                PrintError(arg + L" must come after the -i it belongs to");
                return 2;
            }
            auto &slot = name == L"-o" ? jobs.back().output : jobs.back().fixture;
            if (slot) {
                PrintError(arg + L" was given twice for " + jobs.back().input.wstring());
                return 2;
            }
            slot = fs::path(v);
        }
        else if (name == L"-game") {
            if (!value(v)) return 2;
            Int game = Utils::SafeConvertInt<Int>(v);
            if (game < 7 || game > 14) {
                PrintError(L"-game must be from 7 to 14");
                return 2;
            }
            settings.game = game;
        }
        else if (name == L"-universal")
            settings.universal = true;
        else if (name == L"-noucp")
            settings.ucp = false;
        else if (name == L"-checks") {
            if (!value(v)) return 2;
            if (!ParseChecks(v, settings.options)) {
                PrintError(L"-checks takes teams, names, matchdays, bonuses, all or none");
                return 2;
            }
        }
        else if (name == L"-data") {
            if (!value(v)) return 2;
            dataFolder = fs::path(v);
        }
        else {
            PrintError(L"unknown argument " + arg + L" (use -h for help)");
            return 2;
        }
    }
    if (jobs.empty()) {
        PrintError(L"no scripts given (use -i <script>)");
        return 2;
    }

    if (dataFolder) {
        std::error_code ec;
        if (!fs::is_directory(*dataFolder, ec)) {
            PrintError(L"-data folder not found: " + dataFolder->wstring());
            return 2;
        }
        ReadCompsData(*dataFolder, settings.options);
    }
    else
        ReadCompsData(ExeFolder() / L"data", settings.options);

    int compiled = 0, failed = 0;
    for (auto const &job : jobs) {
        std::error_code ec;
        if (fs::is_directory(job.input, ec)) {
            if (job.fixture) {
                PrintError(L"-f can't be used with a folder (" + job.input.wstring() + L")");
                failed++;
                continue;
            }
            fs::path outFolder = job.output ? *job.output : job.input;
            Vector<fs::path> scripts;
            for (auto const &entry : fs::directory_iterator(job.input, ec)) {
                if (entry.is_regular_file() && Utils::ToLower(entry.path().extension().wstring()) == L".ucpsc")
                    scripts.push_back(entry.path());
            }
            std::sort(scripts.begin(), scripts.end());
            if (scripts.empty())
                Print(L"note: no .ucpsc files in " + job.input.wstring() + L"\n");
            for (auto const &script : scripts) {
                if (CompileScript(script, outFolder / (script.stem().wstring() + L".txt"), std::nullopt, settings))
                    compiled++;
                else
                    failed++;
            }
        }
        else if (fs::is_regular_file(job.input, ec)) {
            fs::path output = job.output ? *job.output : fs::path(job.input).replace_extension(L".txt");
            if (CompileScript(job.input, output, job.fixture, settings))
                compiled++;
            else
                failed++;
        }
        else {
            PrintError(job.input.wstring() + L": file not found");
            failed++;
        }
    }
    if (compiled + failed > 1)
        Print(Utils::Format(L"\n%d compiled, %d failed\n", compiled, failed));
    return failed ? 1 : 0;
}
