/*
  ==============================================================================

   Copyright (c) 2024, 2025 Embody - All Rights Reserved

   Unauthorized copying of this file via any medium is strictly prohibited
   Proprietary and confidential

  ==============================================================================
*/

using System.IO;
using UnrealBuildTool;

public class ImmerseApiHelper: ModuleRules
{
  public ImmerseApiHelper(ReadOnlyTargetRules Target) : base(Target)
  {
    PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

    PublicDependencyModuleNames.AddRange(new string[] {
      "Core",
      "CoreUObject",
      "Engine",
      "InputCore",
      "HeadMountedDisplay",
      "EnhancedInput", 
      "AkAudio",
      "WwiseSoundEngine", 
      "HTTP",
      "Json",
      "JsonUtilities",
      "SlateCore",
      "Slate",
      "UMG"
    });

    PrivateDependencyModuleNames.AddRange(new string[] {
      "Core",
      "CoreUObject",
      "Engine",
      "AkAudio"
    });

    // QR code generator for PS5
    string LibQrCodeInclude = Path.GetFullPath(Path.Combine(ModuleDirectory, "3rd-party/QR-Code-generator"));
    PrivateIncludePaths.Add(LibQrCodeInclude); 
    
    string ThirdParty = Path.GetFullPath(Path.Combine(ModuleDirectory, "../../Plugins/Wwise/ThirdParty"));

    if (Target.Platform == UnrealTargetPlatform.Win64)
    {
      string ImmerseEngineDllDirectory = ThirdParty + "/ImmerseEngine/x64_vc170/Release/";
      RuntimeDependencies.Add(ImmerseEngineDllDirectory + "ImmerseApi.dll");
      RuntimeDependencies.Add(ImmerseEngineDllDirectory + "ImmerseAudioAPI.dll");
      RuntimeDependencies.Add(ImmerseEngineDllDirectory + "ImmerseEngine.dll");
      RuntimeDependencies.Add(ImmerseEngineDllDirectory + "XCurl.dll");
      RuntimeDependencies.Add("$(ProjectDir)/Plugins/Wwise/Content/Data/ImmerseUIInterfaceDefaultStrings.csv", StagedFileType.NonUFS);
      RuntimeDependencies.Add("$(ProjectDir)/Plugins/Wwise/Content/Data/LocalizationKeysTestStrings.csv", StagedFileType.NonUFS);
      RuntimeDependencies.Add("$(ProjectDir)/Plugins/Wwise/Content/Data/LocalizationUnicodeTestStrings.csv", StagedFileType.NonUFS);
      PublicDelayLoadDLLs.Add(ImmerseEngineDllDirectory + "ImmerseApi.dll");
      PublicDelayLoadDLLs.Add(ImmerseEngineDllDirectory + "ImmerseAudioAPI.dll");
      PublicDelayLoadDLLs.Add(ImmerseEngineDllDirectory + "ImmerseEngine.dll");
      PublicDelayLoadDLLs.Add(ImmerseEngineDllDirectory + "XCurl.dll");
    }

    if (Target.Platform == UnrealTargetPlatform.WinGDK)
    {
      string ImmerseEngineDllDirectory = ThirdParty + "/ImmerseEngine/WinGC_vc170/Release/";
      RuntimeDependencies.Add(ImmerseEngineDllDirectory + "ImmerseApi.dll");
      RuntimeDependencies.Add(ImmerseEngineDllDirectory + "ImmerseAudioAPI.dll");
      RuntimeDependencies.Add(ImmerseEngineDllDirectory + "ImmerseEngine.dll");
      RuntimeDependencies.Add(ImmerseEngineDllDirectory + "ImmerseCommerceAPI.dll");
      RuntimeDependencies.Add(ImmerseEngineDllDirectory + "XCurl.dll");
      RuntimeDependencies.Add("$(ProjectDir)/Plugins/Wwise/Content/Data/ImmerseUIInterfaceDefaultStrings.csv", StagedFileType.NonUFS);
      RuntimeDependencies.Add("$(ProjectDir)/Plugins/Wwise/Content/Data/LocalizationKeysTestStrings.csv", StagedFileType.NonUFS);
      RuntimeDependencies.Add("$(ProjectDir)/Plugins/Wwise/Content/Data/LocalizationUnicodeTestStrings.csv", StagedFileType.NonUFS);
      PublicDelayLoadDLLs.Add(ImmerseEngineDllDirectory + "ImmerseApi.dll");
      PublicDelayLoadDLLs.Add(ImmerseEngineDllDirectory + "ImmerseAudioAPI.dll");
      PublicDelayLoadDLLs.Add(ImmerseEngineDllDirectory + "ImmerseEngine.dll");
      PublicDelayLoadDLLs.Add(ImmerseEngineDllDirectory + "ImmerseCommerceAPI.dll");
      PublicDelayLoadDLLs.Add(ImmerseEngineDllDirectory + "XCurl.dll");
    }

    if (Target.Platform == UnrealTargetPlatform.XSX)
    {
      string ImmerseEngineDllDirectory = ThirdParty + "/ImmerseEngine/XboxSeriesX_vc170/Release/";
      RuntimeDependencies.Add(ImmerseEngineDllDirectory + "ImmerseApi.dll");
      RuntimeDependencies.Add(ImmerseEngineDllDirectory + "ImmerseAudioAPI.dll");
      RuntimeDependencies.Add(ImmerseEngineDllDirectory + "ImmerseEngine.dll");
      RuntimeDependencies.Add(ImmerseEngineDllDirectory + "ImmerseCommerceAPI.dll");
      RuntimeDependencies.Add(ImmerseEngineDllDirectory + "XCurl.dll");
      RuntimeDependencies.Add("$(ProjectDir)/Plugins/Wwise/Content/Data/ImmerseUIInterfaceDefaultStrings.csv", StagedFileType.NonUFS);
      RuntimeDependencies.Add("$(ProjectDir)/Plugins/Wwise/Content/Data/LocalizationKeysTestStrings.csv", StagedFileType.NonUFS);
      RuntimeDependencies.Add("$(ProjectDir)/Plugins/Wwise/Content/Data/LocalizationUnicodeTestStrings.csv", StagedFileType.NonUFS);
      PublicDelayLoadDLLs.Add(ImmerseEngineDllDirectory + "ImmerseApi.dll");
      PublicDelayLoadDLLs.Add(ImmerseEngineDllDirectory + "ImmerseAudioAPI.dll");
      PublicDelayLoadDLLs.Add(ImmerseEngineDllDirectory + "ImmerseEngine.dll");
      PublicDelayLoadDLLs.Add(ImmerseEngineDllDirectory + "ImmerseCommerceAPI.dll");
      PublicDelayLoadDLLs.Add(ImmerseEngineDllDirectory + "XCurl.dll");
    }

    if (Target.Platform == UnrealTargetPlatform.PS5)
    {
      string ImmerseEngineDllDirectory = ThirdParty + "/ImmerseEngine/PS5/Release/";
      RuntimeDependencies.Add(ImmerseEngineDllDirectory + "ImmerseAPI.prx");
      RuntimeDependencies.Add(ImmerseEngineDllDirectory + "ImmerseAudioAPI.prx");
      RuntimeDependencies.Add(ImmerseEngineDllDirectory + "ImmerseEngine.prx");
      RuntimeDependencies.Add(ImmerseEngineDllDirectory + "ImmerseCommerceAPI.prx");
      RuntimeDependencies.Add("$(ProjectDir)/Plugins/Wwise/Content/Data/ImmerseUIInterfaceDefaultStrings.csv", StagedFileType.NonUFS);
      RuntimeDependencies.Add("$(ProjectDir)/Plugins/Wwise/Content/Data/LocalizationKeysTestStrings.csv", StagedFileType.NonUFS);
      RuntimeDependencies.Add("$(ProjectDir)/Plugins/Wwise/Content/Data/LocalizationUnicodeTestStrings.csv", StagedFileType.NonUFS);
      PublicDelayLoadDLLs.Add(ImmerseEngineDllDirectory + "ImmerseAPI.prx");
      PublicDelayLoadDLLs.Add(ImmerseEngineDllDirectory + "ImmerseAudioAPI.prx");
      PublicDelayLoadDLLs.Add(ImmerseEngineDllDirectory + "ImmerseEngine.prx");
      PublicDelayLoadDLLs.Add(ImmerseEngineDllDirectory + "ImmerseCommerceAPI.prx");
    }

  }
}