#define WIN32_LEAN_AND_MEAN
#include <Windows.h>

#include <exception>
#include <memory>
#include <cstring>
#include <ctime>

#define DISCORDPP_IMPLEMENTATION
#include "discordpp.h"

#include <lua.hpp> // for lua_state (allows to pass lua context to C++ functions

#include <chrono> // to get current time or current millis
#include <iomanip> // for std::put_time

#include <iostream> // to manipulate strings, streams and format numbers
#include <syncstream>
#include <string>
#include <sstream>
#include <fstream>
#include <locale> 

#include <filesystem> // to manipulate paths

#include <thread> // only used to allow discord ticking (RunCallbacks) every 250ms
#include <atomic>

// When defined, DLL will log everything, from simple info logs to each Lua call to this DLL.
// Error/Fatal logs are still enabled even if not defined
//#define DO_LOG

std::ofstream logfile;

std::osyncstream printlog(const char* func, const char* level)
{
    const auto now = std::chrono::system_clock::now();
    const std::time_t time = std::chrono::system_clock::to_time_t(now);
    std::tm localTime{};
    localtime_s(&localTime, &time);
    std::osyncstream line(logfile);
    line << "[" << std::put_time(&localTime, "%d/%m/%Y %Hh%M") << "] [" << level << "] " << func << ": ";
    return line;
}

std::unique_ptr<discordpp::Client> client;
std::atomic<bool> g_ticking = false;
std::thread g_DiscordThread;
CRITICAL_SECTION g_PresenceLock;

int InitDiscord()
{
    try {
        client = std::make_unique<discordpp::Client>();
        client->SetApplicationId(1494982020776988692ULL);
        return 0;
	} catch (const std::exception& error) {
		client.reset();
        printlog(__func__, "Fatal") << "Discord SDK initialization failed: " << error.what() << std::endl;
        return -1;
	}
}

void DiscordTick()
{
    while (g_ticking)
    {
        {
            EnterCriticalSection(&g_PresenceLock);
            // avoid reading activity when Lua context is currently updating the activity with DC_UpdatePresence
            if (client)
            {
                discordpp::RunCallbacks();
            }
            LeaveCriticalSection(&g_PresenceLock);
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(250));
    }
}

void UpdatePresence(long long started, 
    const char* logo_name, const char* logo_descr,
    const char* small_logo, const char* small_logo_descr,
    const char* map, const char* details)
{

    discordpp::Activity activity;

    activity.SetName("The Cycle: Frontier");
    activity.SetType(discordpp::ActivityTypes::Playing);
    activity.SetDetails(details);
    activity.SetState(map);

    // Since new Social SDK, it's the only way to display state as greyed text next to activity time. Otherwise its displayed as plain white text.
    discordpp::ActivityParty party;
    party.SetId("tcf-party");
    party.SetCurrentSize(1);
    party.SetMaxSize(1);
    party.SetPrivacy(discordpp::ActivityPartyPrivacy::Private);
    activity.SetParty(party);

    discordpp::ActivityAssets assets;

    if (strlen(logo_name) != 0)
    {
        assets.SetLargeImage(logo_name);
    }
    if (strlen(logo_descr) != 0)
    {
        assets.SetLargeText(logo_descr);
    }

    if (strlen(small_logo) != 0)
    {
        assets.SetSmallImage(small_logo);
    }
    if (strlen(small_logo_descr) != 0)
    {
        assets.SetSmallText(small_logo_descr);
    }

    activity.SetAssets(assets);

    discordpp::ActivityButton button1;
    button1.SetLabel("Wanna play?");
    button1.SetUrl("https://github.com/Lucaa8/Prospect/tree/master");
    activity.AddButton(button1);

    discordpp::ActivityTimestamps timestamps;
    timestamps.SetStart(static_cast<uint64_t>(started));
    activity.SetTimestamps(timestamps);

    // Locking because UpdatePresence is called from Lua context, which is not in sync with DiscordTick()
    EnterCriticalSection(&g_PresenceLock);
    if (!client)
    {
        LeaveCriticalSection(&g_PresenceLock);
        return;
    }
    client->UpdateRichPresence(activity, [](discordpp::ClientResult result)
        {
            if (result.Successful()) return;
            printlog("UpdatePresence", "Error") << "Presence update failed: " << result.Error() << std::endl;
        });
    LeaveCriticalSection(&g_PresenceLock);

    #ifdef DO_LOG
    printlog(__func__, "Info") << "Requested Presence Update! Started at: " << started << ", text: " << details << ", state: " << map << std::endl;
    #endif
}

void ShutdownDiscord()
{

    #ifdef DO_LOG
    printlog(__func__, "Info") << "Stopping Discord callback thread." << std::endl;
    #endif

    g_ticking = false;
    if (g_DiscordThread.joinable())
    {
        g_DiscordThread.join();
    }

    // No need of mutex here because DiscordTick() (the async thread) is not running aynmore.
    if (!client) return;

	client->ClearRichPresence();

    #ifdef DO_LOG
    printlog(__func__, "Info") << "Activity cleared, will shutdown discord sdk." << std::endl;
    #endif

    client.reset();
}

extern "C" {

    __declspec(dllexport) int ToStringFormatted(lua_State* L)
    {
        uint32_t number = (uint32_t)luaL_checkinteger(L, 1);
        const char* locale_lang = luaL_checkstring(L, 2);

        std::string locale_str(locale_lang);
        locale_str.append(".UTF-8");

        std::stringstream ss;
        try {
            ss.imbue(std::locale(locale_str));
        }
        catch (const std::runtime_error&) {
            // in case the local does not exists on this system
            ss.imbue(std::locale::classic());
        }

        ss << number;

        std::string formatted = ss.str();
        lua_pushstring(L, formatted.c_str());

        #ifdef DO_LOG
        printlog(__func__, "Info") << "Lua call! Formatted " << number << " to " << formatted << " with locale " << locale_lang << std::endl;
        #endif

        return 1;
    }

    __declspec(dllexport) int GetCurrentMillis(lua_State* L) {
        long long millis = std::chrono::duration_cast<std::chrono::milliseconds> (std::chrono::system_clock::now().time_since_epoch()).count();
        lua_pushinteger(L, (lua_Integer)millis);
        #ifdef DO_LOG
        printlog(__func__, "Info") << "Lua call! Current millis: " << millis << "!" << std::endl;
        #endif
        return 1;
    }

    __declspec(dllexport) int DC_InitDiscord(lua_State* L) {
        int discord_init_result = InitDiscord();
        lua_pushinteger(L, discord_init_result);
        #ifdef DO_LOG
        printlog(__func__, "Info") << "Lua call! Discord init result: " << discord_init_result << "!" << std::endl;
        #endif
        return 1;
    }

    __declspec(dllexport) int DC_Ready(lua_State* L) {
        InitializeCriticalSection(&g_PresenceLock);
        g_ticking = true;
        g_DiscordThread = std::thread(DiscordTick);
        #ifdef DO_LOG
        printlog(__func__, "Info") << "Lua call! Critical section is initialized. Starting discord ticking..." << std::endl;
        #endif
        return 0;
    }

    __declspec(dllexport) int DC_UpdatePresence(lua_State* L) {

        long long started = (long long)luaL_checknumber(L, 1);
        std::string logo_name        = luaL_checkstring(L, 2);
        std::string logo_descr       = luaL_checkstring(L, 3);
        std::string small_logo       = luaL_checkstring(L, 4);
        std::string small_logo_descr = luaL_checkstring(L, 5);
        std::string map              = luaL_checkstring(L, 6);
        std::string details          = luaL_checkstring(L, 7);

        UpdatePresence(started, logo_name.c_str(), logo_descr.c_str(), small_logo.c_str(), small_logo_descr.c_str(), map.c_str(), details.c_str());

        return 0;
    }

    __declspec(dllexport) int DC_ShutdownDiscord(lua_State* L) {
        ShutdownDiscord();
        return 0;
    }

}

BOOL APIENTRY DllMain(HMODULE hModule, DWORD ul_reason_for_call, LPVOID lpReserved)
{
    if (ul_reason_for_call == DLL_PROCESS_ATTACH)
    {
        char modulePath[MAX_PATH];
        GetModuleFileNameA(hModule, modulePath, MAX_PATH);
        const auto logPath = std::filesystem::path(modulePath).parent_path() / L"Prospect.Discord.log";
        logfile = std::ofstream(logPath, std::ios::app);
        #ifdef DO_LOG
        printlog("DllMain", "Info") << "Loaded at address: " << hModule << std::endl;
        printlog("DllMain", "Info") << "Loading in process: " << GetCurrentProcessId() << std::endl;
        #endif
    }
    else if (ul_reason_for_call == DLL_PROCESS_DETACH)
    {
        logfile.close();
    }
    return TRUE;
}


