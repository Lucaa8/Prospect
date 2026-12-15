#define WIN32_LEAN_AND_MEAN
#include <Windows.h>
#include <MinHook.h>
#include <cstdio>
#include "logger.h"
#include "SDK.h"
#include "SDK_Memory.h"
#include <string>

// This exported function can be called from Lua script to skip the intro movie of the cycle frontier
#include "Intro.h"
struct lua_State;
extern "C" __declspec(dllexport) int SkipIntro(lua_State* L)
{
	logger::Print("[Agent] SkipIntro called from Lua\n");
    RequestIntroSkip();
    return 0;
}

std::wstring g_backendUrl;

constexpr uintptr_t OffsetGMalloc = 0x63EC4A0;

/**
 * Function offset, find with "?sdk=".
 */
constexpr uintptr_t OffsetPlayFabApiGetUrl = 0xCEEF00;

/**
 * Function hooks.
 */
typedef SDK::FString(__fastcall* tPlayFabApiGetUrl)(SDK::UPlayFabAPISettings*, const SDK::FString&);

tPlayFabApiGetUrl OldPlayFabApiGetUrl;

SDK::FString __fastcall PlayFabApiGetUrlProxy(SDK::UPlayFabAPISettings* thiz, const SDK::FString& callPath) {
    logger::Print("[Agent] GetURL called with callPath %s\n", callPath.ToString().c_str());

    if (!g_backendUrl.empty())
    {
        return g_backendUrl + std::wstring(callPath.c_str());
    }

    return std::wstring(L"https://127.0.0.1:8443") + std::wstring(callPath.c_str());
}

DWORD WINAPI OnDllAttach(LPVOID base) {
	logger::Print("[Agent] DLL Attached\n");

	wchar_t* backend = nullptr;
	size_t size = 0;
	if (_wdupenv_s(&backend, &size, L"BACKEND") == 0 && backend) {
		g_backendUrl = backend;
		std::free(backend);
		logger::Print("[Agent] Custom backend URL configured: %ls\n", g_backendUrl.c_str());
	}

	const auto hModule = GetModuleHandleW(nullptr);
	const auto hModulePtr = reinterpret_cast<uintptr_t>(hModule);

	// Initialize GMalloc.
	SDK::GMalloc = reinterpret_cast<SDK::FMalloc**>(hModulePtr + OffsetGMalloc);

	// Initialize MinHook.
	if (MH_Initialize() != MH_OK) {
		logger::Print("[Agent] Failed to initialize MinHook\n");
		FreeLibraryAndExitThread(hModule, 1);
	}

	// Hook UPlayFabAPISettings::GetUrl.
	const auto pTarget = reinterpret_cast<LPVOID>(hModulePtr + OffsetPlayFabApiGetUrl);
	const auto ppOriginal = reinterpret_cast<LPVOID*>(&OldPlayFabApiGetUrl);
	const auto mhStatus = MH_CreateHook(pTarget, &PlayFabApiGetUrlProxy, ppOriginal);

	if (mhStatus != MH_OK) {
		logger::Print("[Agent] Failed to create PlayFabAPIGetUrl hook (%d)\n", mhStatus);
		FreeLibraryAndExitThread(hModule, 1);
	}

	if (MH_EnableHook(pTarget) != MH_OK) {
		logger::Print("[Agent] Failed to enable PlayFabAPIGetUrl hook\n");
		FreeLibraryAndExitThread(hModule, 1);
	}

	logger::Print("[Agent] DLL Initialized\n");
	ExitThread(1);
}

BOOL WINAPI DllMain(
    const _In_      HINSTANCE hinstDll,
    const _In_      DWORD     fdwReason,
    const _In_opt_  LPVOID    lpvReserved
) {
	if (fdwReason == DLL_PROCESS_ATTACH) {
		DisableThreadLibraryCalls(hinstDll);

		// Allocate a console.
		AllocConsole();
		freopen_s(reinterpret_cast<FILE**>(stdout), "CONOUT$", "w", stdout);

		// Attach logger.
		logger::Attach();

		// Spawn thread.
		CreateThread(nullptr, 0, OnDllAttach, hinstDll, 0, nullptr);
	} else if (fdwReason == DLL_PROCESS_DETACH) {
		// Detach logger.
		logger::Detach();
	}

    return TRUE;
}
