using UnrealBuildTool;
using System.Collections.Generic;

public class FortniteRoyaleTarget : TargetRules
{
    public FortniteRoyaleTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Game;
        DefaultBuildSettings = BuildSettingsVersion.V2;
        ExtraModuleNames.Add("FortniteRoyale");
    }
}
