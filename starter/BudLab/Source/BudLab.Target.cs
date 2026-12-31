using UnrealBuildTool;

public class BudLabTarget : TargetRules
{
    public BudLabTarget(TargetInfo target) : base(target)
    {
        Type = TargetType.Game;
        DefaultBuildSettings = BuildSettingsVersion.V8;
        IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_9;
        ExtraModuleNames.Add("BudLab");
    }
}
