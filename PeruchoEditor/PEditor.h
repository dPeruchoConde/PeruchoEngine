#pragma once

#include <vector>
#include <string>
#include <mutex>

#include "Entity.h"

using namespace std;

//class Entity;
//
//struct RenderTexture;
//using RenderTexture2D = RenderTexture;

class PEditor
{
public:
    static PEditor& GetInstance();

    //Borro operandos que no quiero que se usen (cast, =)
    PEditor(const PEditor&) = delete;
    PEditor& operator=(const PEditor&) = delete;

    void Start();
    void Update();
    void Render();

    void CloseEditor();

    void BuildEnded();

    void UpdateBuildLog(string newLog);

    bool MovingViewPort = false;

private:
    PEditor() = default;
    ~PEditor() = default;

    void SetUpDocking();

    void DrawEditorDocks();
    void DrawEntitiesPanel();
    void DrawInspector();
    void DrawViewport();
    void RenderViewPort();
    void DrawPopUps();

    void SceneCreationPopUp();
    void SceneSelectionPopUp();
    void NoScenesPopUp();
    void EntityCreationPopUp();
    void BuildingGamePopUp();

    void StartBuild();

    bool firstFrame = true;

    RenderTexture2D ViewportTexture{};

    Entity* SelectedEntity = nullptr;

    bool Simulating = false;

    bool BuildingGame = false;

private:
    Entity* MainEditorCamera = nullptr;

    string CurrentScene = "";

    vector<string> BuildLog;
    mutex BuildLogMutex;

    bool ShowBuildWindow = false;
};

