// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

#include "UObject/GeneratedCppIncludes.h"
#include "NavesUSFXLab032026/NavesUSFXLab032026GameMode.h"
#ifdef _MSC_VER
#pragma warning (push)
#pragma warning (disable : 4883)
#endif
PRAGMA_DISABLE_DEPRECATION_WARNINGS
void EmptyLinkFunctionForGeneratedCodeNavesUSFXLab032026GameMode() {}
// Cross Module References
	NAVESUSFXLAB032026_API UClass* Z_Construct_UClass_ANavesUSFXLAB032026GameMode_NoRegister();
	NAVESUSFXLAB032026_API UClass* Z_Construct_UClass_ANavesUSFXLAB032026GameMode();
	ENGINE_API UClass* Z_Construct_UClass_AGameModeBase();
	UPackage* Z_Construct_UPackage__Script_NavesUSFXLab032026();
// End Cross Module References
	void ANavesUSFXLAB032026GameMode::StaticRegisterNativesANavesUSFXLAB032026GameMode()
	{
	}
	UClass* Z_Construct_UClass_ANavesUSFXLAB032026GameMode_NoRegister()
	{
		return ANavesUSFXLAB032026GameMode::StaticClass();
	}
	struct Z_Construct_UClass_ANavesUSFXLAB032026GameMode_Statics
	{
		static UObject* (*const DependentSingletons[])();
#if WITH_METADATA
		static const UE4CodeGen_Private::FMetaDataPairParam Class_MetaDataParams[];
#endif
		static const FCppClassTypeInfoStatic StaticCppClassTypeInfo;
		static const UE4CodeGen_Private::FClassParams ClassParams;
	};
	UObject* (*const Z_Construct_UClass_ANavesUSFXLAB032026GameMode_Statics::DependentSingletons[])() = {
		(UObject* (*)())Z_Construct_UClass_AGameModeBase,
		(UObject* (*)())Z_Construct_UPackage__Script_NavesUSFXLab032026,
	};
#if WITH_METADATA
	const UE4CodeGen_Private::FMetaDataPairParam Z_Construct_UClass_ANavesUSFXLAB032026GameMode_Statics::Class_MetaDataParams[] = {
		{ "Comment", "// GameMode del laboratorio 3\n// Maneja el ciclo completo:\n// 5 seg movimiento autonomo \xe2\x86\x92 5 seg formacion \xe2\x86\x92 5 seg autonomo \xe2\x86\x92 ...\n" },
		{ "HideCategories", "Info Rendering MovementReplication Replication Actor Input Movement Collision Rendering Utilities|Transformation" },
		{ "IncludePath", "NavesUSFXLab032026GameMode.h" },
		{ "ModuleRelativePath", "NavesUSFXLab032026GameMode.h" },
		{ "ShowCategories", "Input|MouseInput Input|TouchInput" },
		{ "ToolTip", "GameMode del laboratorio 3\nManeja el ciclo completo:\n5 seg movimiento autonomo \xe2\x86\x92 5 seg formacion \xe2\x86\x92 5 seg autonomo \xe2\x86\x92 ..." },
	};
#endif
	const FCppClassTypeInfoStatic Z_Construct_UClass_ANavesUSFXLAB032026GameMode_Statics::StaticCppClassTypeInfo = {
		TCppClassTypeTraits<ANavesUSFXLAB032026GameMode>::IsAbstract,
	};
	const UE4CodeGen_Private::FClassParams Z_Construct_UClass_ANavesUSFXLAB032026GameMode_Statics::ClassParams = {
		&ANavesUSFXLAB032026GameMode::StaticClass,
		"Game",
		&StaticCppClassTypeInfo,
		DependentSingletons,
		nullptr,
		nullptr,
		nullptr,
		UE_ARRAY_COUNT(DependentSingletons),
		0,
		0,
		0,
		0x008802ACu,
		METADATA_PARAMS(Z_Construct_UClass_ANavesUSFXLAB032026GameMode_Statics::Class_MetaDataParams, UE_ARRAY_COUNT(Z_Construct_UClass_ANavesUSFXLAB032026GameMode_Statics::Class_MetaDataParams))
	};
	UClass* Z_Construct_UClass_ANavesUSFXLAB032026GameMode()
	{
		static UClass* OuterClass = nullptr;
		if (!OuterClass)
		{
			UE4CodeGen_Private::ConstructUClass(OuterClass, Z_Construct_UClass_ANavesUSFXLAB032026GameMode_Statics::ClassParams);
		}
		return OuterClass;
	}
	IMPLEMENT_CLASS(ANavesUSFXLAB032026GameMode, 168613010);
	template<> NAVESUSFXLAB032026_API UClass* StaticClass<ANavesUSFXLAB032026GameMode>()
	{
		return ANavesUSFXLAB032026GameMode::StaticClass();
	}
	static FCompiledInDefer Z_CompiledInDefer_UClass_ANavesUSFXLAB032026GameMode(Z_Construct_UClass_ANavesUSFXLAB032026GameMode, &ANavesUSFXLAB032026GameMode::StaticClass, TEXT("/Script/NavesUSFXLab032026"), TEXT("ANavesUSFXLAB032026GameMode"), false, nullptr, nullptr, nullptr);
	DEFINE_VTABLE_PTR_HELPER_CTOR(ANavesUSFXLAB032026GameMode);
PRAGMA_ENABLE_DEPRECATION_WARNINGS
#ifdef _MSC_VER
#pragma warning (pop)
#endif
