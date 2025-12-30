// Copyright 2020-2021 CesiumGS, Inc. and Contributors

using UnrealBuildTool;

public class CesiumForUnrealSamples : ModuleRules
{
    public CesiumForUnrealSamples(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

        PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine", "InputCore",  "UMG","ProceduralMeshComponent","Json",
            "JsonUtilities","WebSockets","GeometryFramework","GeometryCore" });

        if (Target.Type == TargetRules.TargetType.Editor)
        {
            PublicDependencyModuleNames.AddRange(new string[] {
                "GeoReferencing",
                "VaRest"
            });

            PrivateDependencyModuleNames.AddRange(new string[] {
                "SlateCore",
                 "Slate",
                
            });
        }
        else
        {
            PublicDependencyModuleNames.AddRange(new string[] {
                "GeoReferencing",
                "VaRest"
            });

        }
    }
}
