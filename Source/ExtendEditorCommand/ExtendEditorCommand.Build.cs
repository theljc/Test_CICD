using UnrealBuildTool;
using System.IO;

public class ExtendEditorCommand : ModuleRules
{
    public ExtendEditorCommand(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = ModuleRules.PCHUsageMode.UseExplicitOrSharedPCHs;

        PublicDependencyModuleNames.AddRange(
            new string[]
            {
                "Core",
            }
        );

        PrivateDependencyModuleNames.AddRange(
            new string[]
            {
                "CoreUObject",
                "Engine",
                "Slate",
                "SlateCore",
                "InputCore",
                "EditorFramework",
                "UnrealEd",
                "LevelEditor",
                "MainFrame",
                "AppFramework",
                "EditorStyle",
                "ToolMenus",
            }
        );

        // 添加 InputBindingEditor 模块的 Private 目录到 include path，
        // 以便直接使用 SChordEditBox / SChordEditor
        string InputBindingEditorPrivatePath = Path.Combine(
            EngineDirectory, "Source", "Editor", "InputBindingEditor", "Private");
        PrivateIncludePaths.Add(InputBindingEditorPrivatePath);
    }
}