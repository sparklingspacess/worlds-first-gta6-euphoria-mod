#define NOMINMAX
#define _CRT_SECURE_NO_WARNINGS
#include <Windows.h>
#include <cstdint>
#include <shlobj.h>
#include <TlHelp32.h>
#include <process.h>
#include <vector>
#include <cstdio>  
#include <algorithm>
#include "util.h"
#include "hook.h"
#define TRUE_IN_FLOAT_LANGUAGE 1.875f

uint32_t ragdollHashes[] = {
	//TODO: Not complete
	0x00bc2fbf, 0x01b56625, 0x02b802a4, 0x04fe0481, 0x07c37a39,
	0x07f3331e, 0x08527dce, 0x0937d4aa, 0x09d1e318, 0x0a9f7bf9,
	0x1478a2d6, 0x16cad76f, 0x19c45f43, 0x1c30e090, 0x1cd9a535,
	0x1d4441e1, 0x235813c9, 0x2438b49d, 0x24874164, 0x25e5cf6f,
	0x28e01cd6, 0x2ae17364, 0x2c93611e, 0x2df9a56e, 0x2ee44102,
	0x2f7eba5d, 0x30eaa0b7, 0x337f962f, 0x340f6bc2, 0x378d87a7,
	0x3810458f, 0x3879756f, 0x38dac297, 0x3a9f86e2, 0x3ae65a0e,
	0x3ba0f856, 0x3c4f4dd4, 0x3d0a9407, 0x3d2d5b0e, 0x3f009c2d,
	0x400f3c6a, 0x437a3833, 0x4398d111, 0x44993309, 0x44d270fd,
	0x4946278c, 0x496bbcb6, 0x4d26ebd8, 0x4f365c5a, 0x4f692275,
	0x55c5d92c, 0x568014df, 0x58a7baf6, 0x5a4c4f0a, 0x5e6c1227,
	0x60653eb1, 0x647dbd4e, 0x64fbe178, 0x6784486f, 0x69451143,
	0x6a607bfc, 0x6ac501c6, 0x6ae530f8, 0x701fb29a, 0x70e4a8a6,
	0x70ff839a, 0x7163ec77, 0x7184e59c, 0x759dd97e, 0x7608bf27,
	0x777babe0, 0x77ace4fd, 0x78de4424, 0x796886a3, 0x7b2279e7,
	0x7b8519f0, 0x7c13da69, 0x818f6f6d, 0x824635a6, 0x844aea4b,
	0x8604ce0e, 0x862614ea, 0x864b1454, 0x887e949f, 0x8bd0cb16,
	0x8d761bf5, 0x8d92bb15, 0x94192257, 0x99e0c9cf, 0x9b2013d8,
	0x9c8e7248, 0x9df0f9ae, 0x9eebdcec, 0x9f4cdb13, 0x9fbcaa3f,
	0xa12d3306, 0xa290d801, 0xa3717aa5, 0xa57bf808, 0xa5a41258,
	0xa631da0f, 0xa749fd83, 0xa926bea7, 0xac43975a, 0xacc1f743,
	0xb07f6daf, 0xb2492951, 0xb3fb743e, 0xb63585db, 0xb7e6e53d,
	0xb8cf6354, 0xb8e001eb, 0xb9182e49, 0xb9f80ee4, 0xbab15550,
	0xbc0db9b4, 0xbd8ff46e, 0xbdce07ef, 0xbe3fa7e0, 0xc04df340,
	0xc36388c6, 0xc387e165, 0xc5d727c6, 0xc658aa24, 0xc6c605c6,
	0xc8c68c4e, 0xc9412b5e, 0xca4f4b14, 0xcb5b2cd0, 0xcc6f5dae,
	0xcd1d64a5, 0xcdce0816, 0xcf3db00b, 0xcf533e8f, 0xd1b7ed4e,
	0xd2fe6970, 0xd3f3f99e, 0xd43e6c76, 0xd47ae29c, 0xd4a43f45,
	0xd69ebd82, 0xd8c42009, 0xd8c981d2, 0xd9d9cf66, 0xe289abbe,
	0xe2b511f7, 0xe425ccd1, 0xe4437a4f, 0xe8f0d905, 0xe9a47ee7,
	0xea018aa1, 0xea1861b3, 0xead6ac17, 0xec867439, 0xed8f53fe,
	0xee50ee60, 0xf17ee4be, 0xf2c5c280, 0xf3637c25, 0xf42c6c71,
	0xf4b14adb, 0xf7afe967, 0xf9880bce, 0xfad58364,
};

enum eTagType : uint8_t
{
	tBool = 0,
	tInt8 = 1,
	tByte = 2,
	tInt16 = 3,
	tShort = 4,
	tInt32 = 5,
	_tInt32 = 6, //int32 via 64 bit truncation
	tFloat32 = 7,
	tVec4 = 25,
	tVec4Mask = 26,
	tInt64 = 28,
	tUint64 = 29,
	//all just duplicates of uint64
	tFloat16 = 30,
	_tInt64 = 31,
	tFloat64 = 33,
};

#pragma pack(push, 1)

struct Value
{
	uint8_t unk1[0x18];
	uint32_t hash;
	eTagType tag;
	uint8_t unk2[0x24 - 0x1d];
	double rawValue;
};

struct ValueContainer
{
	uint8_t unk1[0x8];
	Value* value;
};

#pragma pack(pop)

static_assert(offsetof(Value, tag) == 0x1c, "bad Value::tag offset");
static_assert(offsetof(Value, hash) == 0x18, "bad Value::hash offset");
static_assert(offsetof(Value, rawValue) == 0x24, "bad Value::rawValue offset");
static_assert(offsetof(ValueContainer, value) == 0x08, "bad ValueContainer::value offset");

using PushValueFn = void(__fastcall*)(void*, void*, ValueContainer*, void*);
Hook pushValueHook;
PushValueFn pushValue;

bool IsRagdollHash(uint32_t h)
{
	return std::binary_search(std::begin(ragdollHashes), std::end(ragdollHashes), h);
}

void __fastcall HkPushValue(void* ctx, void* dest, ValueContainer* container, void* unk1)
{
	//Not Euphoria specific, it's used everywhere.
	Value* value = container->value;
	if (value->hash == HashString("fBalanceRecoveryRate"))
	{
		value->tag = eTagType::tFloat32;
		value->rawValue = 1.7f;
	}
	else if (value->hash == HashString("EnableStaticBalance"))
	{
		value->tag = eTagType::tByte;
		value->rawValue = TRUE_IN_FLOAT_LANGUAGE;
	}
	else if (value->hash == HashString("staticBalance"))
	{
		value->tag = eTagType::tByte;
		value->rawValue = TRUE_IN_FLOAT_LANGUAGE;
	}
	else if (value->hash == HashString("MinBalanceDuration"))
	{
		value->tag = eTagType::tFloat32;
		value->rawValue = 2.1f;
	}
	else if (value->hash == HashString("MaxBalanceDuration"))
	{
		value->tag = eTagType::tFloat32;
		value->rawValue = 7.1f;
	}
	else if (value->hash == HashString("StaggerTimeMin"))
	{
		value->tag = eTagType::tFloat32;
		value->rawValue = 1.9f;
	}
	else if (value->hash == HashString("StaggerTimeMax"))
	{
		value->tag = eTagType::tFloat32;
		value->rawValue = 4.0f;
	}
	else if (value->hash == HashString("WritheDurationSecondsMin"))
	{
		value->tag = eTagType::tFloat32;
		value->rawValue = 1.6f;
	}
	else if (value->hash == HashString("WritheDurationSecondsMax"))
	{
		value->tag = eTagType::tFloat32;
		value->rawValue = 9.0f;
	}
	else if (value->hash == HashString("WritheReactLookChance"))
	{
		value->tag = eTagType::tFloat32;
		value->rawValue = 0.8f;
	}
	//These require more checks so we don't change random things
	else if (value->hash == HashString("maxSteps") && value->tag == eTagType::_tInt32)
	{
		value->tag = eTagType::_tInt32;
		value->rawValue = 12.0f;
	}
	else if (value->hash == HashString("DoPairedStep") && value->tag == eTagType::tBool)
	{
		value->tag = eTagType::tBool;
		value->rawValue = TRUE_IN_FLOAT_LANGUAGE;
	}
	else if (value->hash == HashString("SpineBendScale") && value->tag == eTagType::tFloat32)
	{
		value->tag = eTagType::tFloat32;
		value->rawValue = 0.12f;
	}
	else if (value->hash == HashString("UseInputPose") && value->tag == eTagType::tBool)
	{
		value->tag = eTagType::tBool;
		value->rawValue = TRUE_IN_FLOAT_LANGUAGE;
	}
	else if (value->hash == HashString("MinReachRatio") && value->tag == eTagType::tFloat32)
	{
		value->tag = eTagType::tFloat32;
		value->rawValue = 0.2f;
	}
	if (IsRagdollHash(value->hash))
	{
		char buf[128];
		snprintf(buf, sizeof(buf), "Hash : %u Raw Value : %f Destination : %llu", value->hash, value->rawValue, (unsigned long long)(uintptr_t)dest);
		Log("Value Pushed", buf);
	}
	pushValue(ctx, dest, container, unk1);
}

uintptr_t FindModuleBase(const wchar_t* prefix, uint64_t minSizeOnDisk = 80ull * 1024 * 1024)
{
	HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPMODULE | TH32CS_SNAPMODULE32, GetCurrentProcessId());
	if (snap == INVALID_HANDLE_VALUE)
	{
		return 0x0;
	}
	MODULEENTRY32W me { sizeof(me) };
	uintptr_t base = 0;
	if (Module32FirstW(snap, &me))
	{
		do
		{
			if (wcsncmp(me.szModule, prefix, wcslen(prefix)) != 0)
			{
				continue;
			}
			WIN32_FILE_ATTRIBUTE_DATA fad{};
			if (GetFileAttributesExW(me.szExePath, GetFileExInfoStandard, &fad))
			{
				ULARGE_INTEGER size;
				size.HighPart = fad.nFileSizeHigh;
				size.LowPart = fad.nFileSizeLow;
				if (size.QuadPart > minSizeOnDisk)
				{
					base = reinterpret_cast<uintptr_t>(me.modBaseAddr);
					break;
				}
			}
		} while (Module32NextW(snap, &me));
	}
	CloseHandle(snap);
	return base;
}

unsigned __stdcall MainThread(void* arg)
{

	//If we don't already have one
	AllocConsole();
	FILE* f;
	freopen_s(&f, "CONOUT$", "w", stdout);
	freopen_s(&f, "CONOUT$", "w", stderr);
	freopen_s(&f, "CONIN$", "r", stdin);

	MH_Initialize();

	uintptr_t base = FindModuleBase(L"larp-image-");
	uint8_t* target = (uint8_t*)(base + 0x4da75c0);

	while (target[0] != 0x56)
	{
		base = FindModuleBase(L"larp-image-");
		target = (uint8_t*)(base + 0x4da75c0);
		Sleep(50);
	}

	pushValueHook.Create((uintptr_t)target, reinterpret_cast<void*>(&HkPushValue), reinterpret_cast<LPVOID*>(&pushValue));
	pushValueHook.Enable();

	return 0;

}

BOOL APIENTRY DllMain(HMODULE hModule, DWORD bootType, LPVOID lpReserved)
{
	switch (bootType)
	{
	case DLL_PROCESS_ATTACH:
	{
		_beginthreadex(nullptr, 0, MainThread, nullptr, 0, nullptr);
		break;
	}
	case DLL_PROCESS_DETACH:
	{
		break;
	}
	}
	return TRUE;
}
