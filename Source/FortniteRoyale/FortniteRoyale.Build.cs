using UnrealBuildTool;

public class FortniteRoyale : ModuleRules
{
    public FortniteRoyale(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

        PublicDependencyModuleNames.AddRange(new string[]
        {
            "Core",
            "CoreUObject",
            "Engine",
            "InputCore",
            "UMG",
            "Slate",
            "SlateCore",
            "GameplayTasks"
        });

        PrivateDependencyModuleNames.AddRange(new string[] { "RenderCore", "RHI" });
    }
}
