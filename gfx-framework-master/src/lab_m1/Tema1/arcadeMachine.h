#pragma once

#include "components/simple_scene.h"
#include "components/text_renderer.h"
#include "lab_m1/Tema1/editor.h"
#include "lab_m1/Tema1/game.h"


namespace m1
{
    class ArcadeMachine : public gfxc::SimpleScene
    {
    public:
        ArcadeMachine();
        ~ArcadeMachine();

        void Init() override;

    private:
        void FrameStart() override;
        void Update(float deltaTimeSeconds) override;
        void FrameEnd() override;

        void OnInputUpdate(float deltaTime, int mods) override;
        void OnKeyPress(int key, int mods) override;
        void OnKeyRelease(int key, int mods) override;
        void OnMouseMove(int mouseX, int mouseY, int deltaX, int deltaY) override;
        void OnMouseBtnPress(int mouseX, int mouseY, int button, int mods) override;
        void OnMouseBtnRelease(int mouseX, int mouseY, int button, int mods) override;
        void OnMouseScroll(int mouseX, int mouseY, int offsetX, int offsetY) override;
        void OnWindowResize(int width, int height) override;

        void meshInit(glm::ivec2 resolution);
        void renderEditorLayout(glm::ivec2 resolution);
        void renderEditorGrid(glm::ivec2 resolution);
        void renderEditorBar(glm::ivec2 resolution);
        void renderEditorStartButton(glm::ivec2 resolution);
        void renderEditorBlock(glm::ivec2 resolution);
        void renderBlockAtCursor();

        void renderGameBricks(glm::ivec2 resolution);
        void renderGamePaddle(glm::ivec2 resolution);
        void renderGameHUD();
        void renderGameBall();

        void renderGameOver();

        void computeShakeOffset(float deltaTimeSeconds);

        gfxc::TextRenderer* textRenderer;

    protected:
        glm::mat3 modelMatrix;

        bool isDragging;
        bool startGame;

        editor::Editor editor;
        game::Game game;

        glm::vec2 shakeOffset;
    };
}   // namespace m1
