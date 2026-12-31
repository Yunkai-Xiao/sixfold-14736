using UnrealBuildTool;

public class SixfoldTarget : TargetRules
{
    public SixfoldTarget(TargetInfo target) : base(target)
    {
        Type = TargetType.Game;
        DefaultBuildSettings = BuildSettingsVersion.V8;
        IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_9;
        ExtraModuleNames.Add("Sixfold");
    }
}
