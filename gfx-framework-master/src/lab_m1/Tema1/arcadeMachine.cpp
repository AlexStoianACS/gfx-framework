#include "lab_m1/Tema1/ArcadeMachine.h"

#include <vector>
#include <iostream>

#include "lab_m1/Tema1/obj2D.h"
#include "lab_m1/Tema1/transf2D.h"


using namespace std;
using namespace m1;



ArcadeMachine::ArcadeMachine()
{
}


ArcadeMachine::~ArcadeMachine()
{
}

void ArcadeMachine::meshInit(glm::ivec2 resolution)
{
    glm::vec3 corner = glm::vec3(0, 0, 0);
    float width;
    float height;

    // block panel outlines
    width = editor.GetPanelWidth();
    height = editor.GetPanelHeight();
    Mesh* blockOutline = obj2D::CreateRectangle("blockOutline", corner, width, height, glm::vec3(1, 0, 0));
    AddMeshToList(blockOutline);

    //editor window outline
    width = editor.GetWindowWidth();
    height = editor.GetWindowHeight();
    Mesh* windowOutline = obj2D::CreateRectangle("windowOutline", corner, width, height, glm::vec3(1, 0, 0));
    AddMeshToList(windowOutline);

    // grid outline
    width = editor.GetGridWidth();
    height = editor.GetGridHeight();
    Mesh* gridOutline = obj2D::CreateRectangle("gridOutline", corner, width, height, glm::vec3(0, 0, 1));
    AddMeshToList(gridOutline);

    // grid block
    width = editor.GetBlockWidth();
    Mesh* gridBlock = obj2D::CreateSquare("gridBlock", corner, width, glm::vec3(0, 0.5f, 1));
    AddMeshToList(gridBlock);

    // bar block
    width = editor.GetBarBlockWidth();
    Mesh* barBlock = obj2D::CreateSquare("barBlock", corner, width, glm::vec3(0, 1, 0));
    AddMeshToList(barBlock);

    // start button
    width = editor.GetBarBlockWidth();
    Mesh* startButtonGreen = obj2D::CreateStartButton("startButtonGreen", corner, width, glm::vec3(0, 1, 0));
    AddMeshToList(startButtonGreen);
    Mesh* startButtonRed = obj2D::CreateStartButton("startButtonRed", corner, width, glm::vec3(1, 0, 0));
    AddMeshToList(startButtonRed);

    // ship block
    width = editor.GetShipBlockWidth();
    Mesh* shipBlock = obj2D::CreateShipBlock("shipBlock", corner, width, glm::vec3(0.60, 0.60, 0.60), glm::vec3(0.90, 0.90, 0.90));
    AddMeshToList(shipBlock);

    // game blue brick
    width = game.GetBrickWidth();
    height = game.GetBrickHeight();
    Mesh* blueBrick = obj2D::CreateBrick("blueBrick", corner, width, height, glm::vec3(0, 0, 1));
    AddMeshToList(blueBrick);

    // game red brick
    width = game.GetBrickWidth();
    height = game.GetBrickHeight();
    Mesh* redBrick = obj2D::CreateBrick("redBrick", corner, width, height, glm::vec3(1, 0, 0));
    AddMeshToList(redBrick);

    // game green brick
    width = game.GetBrickWidth();
    height = game.GetBrickHeight();
    Mesh* greenBrick = obj2D::CreateBrick("greenBrick", corner, width, height, glm::vec3(0, 1, 0));
    AddMeshToList(greenBrick);

    // game purple brick
    width = game.GetBrickWidth();
    height = game.GetBrickHeight();
    Mesh* purpleBrick = obj2D::CreateBrick("purpleBrick", corner, width, height, glm::vec3(0.5, 0.1, 0.5));
    AddMeshToList(purpleBrick);

    // game yellow brick
    width = game.GetBrickWidth();
    height = game.GetBrickHeight();
    Mesh* yellowBrick = obj2D::CreateBrick("yellowBrick", corner, width, height, glm::vec3(1, 1, 0));
    AddMeshToList(yellowBrick);

    // game ball
    float radius = game.GetBallRadius();
    Mesh* gameBall = obj2D::CreateBall("gameBall", corner, radius, glm::vec3(1, 1, 1));
    AddMeshToList(gameBall);
}

void ArcadeMachine::renderEditorLayout(glm::ivec2 resolution)
{
    // render block panel outlines
    modelMatrix = glm::mat3(1);
    modelMatrix *= transf2D::Translate(1, resolution.y / 3);
    RenderMesh2D(meshes["blockOutline"], shaders["VertexColor"], modelMatrix);

    // render window outline
    modelMatrix = glm::mat3(1);
    modelMatrix *= transf2D::Translate(1, 0);
    RenderMesh2D(meshes["windowOutline"], shaders["VertexColor"], modelMatrix);

    // render grid outline
    modelMatrix = glm::mat3(1);
    modelMatrix *= transf2D::Translate(290, 10);
    RenderMesh2D(meshes["gridOutline"], shaders["VertexColor"], modelMatrix);
}

void ArcadeMachine::renderEditorGrid(glm::ivec2 resolution)
{
    auto& grid = editor.GetGrid();
    float gridRows = editor.GetHeight();
    float gridCols = editor.GetWidth();

    float blockWidth = editor.GetBlockWidth();
    float spaceBetween = 20;

    // grid's top corner coordinates

    // panel width + offset
    int startX = editor.GetPanelWidth() + 10;
    // offset + grid height
    int startY = 10 + editor.GetGridHeight();

    int offset;
    std::string blockType;

    for (int i = 0; i < gridRows; i++) {
        for (int j = 0; j < gridCols; j++) {
            if (grid[i][j] == editor::BlockType::Empty) {
                offset = 0;
                blockType = "gridBlock";
            }
            else {
                offset = 10;
                blockType = "shipBlock";
            }

            modelMatrix = glm::mat3(1);
            modelMatrix *= transf2D::Translate(startX + spaceBetween + j * (blockWidth + spaceBetween) - offset,
                                               startY - spaceBetween - blockWidth - i * (blockWidth + spaceBetween) - offset);
            RenderMesh2D(meshes[blockType], shaders["VertexColor"], modelMatrix);
        }
    }
}

void ArcadeMachine::renderEditorBar(glm::ivec2 resolution)
{
    int spaceBetween = 30;
    int startPosX = editor.GetPanelWidth() + 30;
    int endPosX = resolution.x - editor.GetBarBlockWidth() - 2 * spaceBetween;
    int blockCount = editor.GetBlockCount();

    if (10 - blockCount >= 0) {

        int barBlockWidth = editor.GetBarBlockWidth();
        int gridHeight = editor.GetGridHeight();

        for (int i = 0; i < 10 - blockCount; i++) {
            modelMatrix = glm::mat3(1);
            modelMatrix *= transf2D::Translate(startPosX + i * (barBlockWidth + spaceBetween),
                                               10 + gridHeight + 45);
            RenderMesh2D(meshes["barBlock"], shaders["VertexColor"], modelMatrix);
        }
    }
}

void ArcadeMachine::renderEditorStartButton(glm::ivec2 resolution)
{
    int panelWidth = editor.GetPanelWidth();
    int barBlockWidth = editor.GetBarBlockWidth();
    int spaceBetween = 30;
    int gridHeight = editor.GetGridHeight();

    modelMatrix = glm::mat3(1);
    modelMatrix *= transf2D::Translate(panelWidth + 10 * barBlockWidth + 11 * spaceBetween, 10 + gridHeight + 45);
    if (editor.isShipValid()) {
        RenderMesh2D(meshes["startButtonGreen"], shaders["VertexColor"], modelMatrix);
    }
    else {
        RenderMesh2D(meshes["startButtonRed"], shaders["VertexColor"], modelMatrix);
    }
}

void ArcadeMachine::renderEditorBlock(glm::ivec2 resolution)
{
    int panelWidth = editor.GetPanelWidth();
    int panelHeight = editor.GetPanelHeight();

    // render ship block in panel
    modelMatrix = glm::mat3(1);
    modelMatrix *= transf2D::Translate(panelWidth / 2 - 30, panelHeight + panelHeight / 2 - 30);
    RenderMesh2D(meshes["shipBlock"], shaders["VertexColor"], modelMatrix);
}

void ArcadeMachine::renderBlockAtCursor()
{
    if (isDragging) {
        glm::ivec2 cursorPos = window->GetCursorPosition();
        glm::ivec2 resolution = window->GetResolution();

        int shipBlockWidth = editor.GetShipBlockWidth();
        int auxMouseY = resolution.y - cursorPos.y;

        modelMatrix = glm::mat3(1);
        modelMatrix *= transf2D::Translate(cursorPos.x - shipBlockWidth / 2, auxMouseY - shipBlockWidth / 2);
        RenderMesh2D(meshes["shipBlock"], shaders["VertexColor"], modelMatrix);
    }
}

void ArcadeMachine::renderGameBricks(glm::ivec2 resolution)
{
    auto& grid = game.GetGrid();
    int gridRows = grid.size();
    int gridCols = grid[0].size();

    int brickWidth = game.GetBrickWidth();
    int brickHeight = game.GetBrickHeight();
    int spaceBetween = 5;

    int startX = spaceBetween;
    int startY = 660 - brickHeight - spaceBetween;

    std::string blockType;

    for (int i = 0; i < gridRows; i++) {
        for (int j = 0; j < gridCols; j++) {

            bool isBeingDestroyed = false;

            // look for animation
            for (auto& anim : game.GetAnimations()) {
                if (anim.row == i && anim.col == j) {
                    isBeingDestroyed = true;

                    if (anim.type == game::BlockType::BlueBlock) {
                        blockType = "blueBrick";
                    }
                    else if (anim.type == game::BlockType::GreenBlock) {
                        blockType = "greenBrick";
                    }
                    else if (anim.type == game::BlockType::YellowBlock) {
                        blockType = "yellowBrick";
                    }

                    break;
                }
            }

            // block that has already been destroyed; skip
            if (grid[i][j] == game::BlockType::Empty && !isBeingDestroyed) {
                continue;
            }

            if (grid[i][j] == game::BlockType::BlueBlock) {
                blockType = "blueBrick";
            }
            else if (grid[i][j] == game::BlockType::RedBlock) {
                blockType = "redBrick";
            }
            else if (grid[i][j] == game::BlockType::PurpleBlock) {
                blockType = "purpleBrick";
            }
            else if(grid[i][j] == game::BlockType::GreenBlock) {
                blockType = "greenBrick";
            }
            else if (grid[i][j] == game::BlockType::YellowBlock) {
                blockType = "yellowBrick";
            }

            modelMatrix = glm::mat3(1);

            // get scale
            float scale = 1.0f;
            for (auto& anim : game.GetAnimations()) {
                if (anim.row == i && anim.col == j) {
                    scale = anim.scale;
                    break;
                }
            }

            float posX = startX + j * (brickWidth + spaceBetween) + brickWidth / 2.0f;
            float posY = startY - i * (brickHeight + spaceBetween) + brickHeight / 2.0f;

            modelMatrix *= transf2D::Translate(shakeOffset.x, shakeOffset.y);
            modelMatrix *= transf2D::Translate(posX, posY);
            modelMatrix *= transf2D::Scale(scale, scale);
            modelMatrix *= transf2D::Translate(-brickWidth / 2.0f, -brickHeight / 2.0f);

            RenderMesh2D(meshes[blockType], shaders["VertexColor"], modelMatrix);
        }
    }
}

void ArcadeMachine::renderGamePaddle(glm::ivec2 resolution)
{
    float paddlePos = game.GetPaddlePos();

    modelMatrix = glm::mat3(1);
    modelMatrix *= transf2D::Translate(shakeOffset.x, shakeOffset.y);
    modelMatrix *= transf2D::Translate(paddlePos, 20);
    RenderMesh2D(meshes["paddle"], shaders["VertexColor"], modelMatrix);
}

void ArcadeMachine::renderGameHUD()
{
    const float kTopY = 10.f;
    const float kLeftX = 10.f;
    const glm::vec3 kTextColor = glm::vec3(1.0f, 1.0f, 1.0f);

    int score = game.GetScore();
    int lives = game.GetLives();
    int blocksRemaining = game.GetBlockCount();

    std::string scoreText = "Score: " + std::to_string(score);
    textRenderer->RenderText(scoreText, kLeftX, kTopY, 1.0f, kTextColor);

    std::string livesText = "Lives: " + std::to_string(lives);
    textRenderer->RenderText(livesText, kLeftX + 1160.0f, kTopY, 1.0f, kTextColor);

    std::string blocksText = "Blocks: " + std::to_string(blocksRemaining);
    textRenderer->RenderText(blocksText, kLeftX + 580.0f, kTopY, 1.0f, kTextColor);
}

void ArcadeMachine::renderGameBall()
{
    glm::vec2 pos = game.GetBallPos();

    modelMatrix = glm::mat3(1);
    modelMatrix *= transf2D::Translate(pos.x, pos.y);
    RenderMesh2D(meshes["gameBall"], shaders["VertexColor"], modelMatrix);
}

void ArcadeMachine::renderGameOver()
{
    glm::ivec2 resolution = window->GetResolution();

    std::string gameOverText = "GAME OVER";
    float scaleGameOver = 3.0f;

    std::string finalScoreText = "Final score: " + std::to_string(game.GetScore());
    float scaleFinalScore = 1.5f;

    std::string youWinText = "YOU WIN !";

    float x = (resolution.x - gameOverText.size() * 10.0f * scaleGameOver) / 2.0f;
    float y = resolution.y / 2.0f;

    if (game.GetLives() == 0) {
        textRenderer->RenderText(gameOverText, x, y, scaleGameOver, glm::vec3(1.0f, 0.0f, 0.0f));
    }
    else if (game.GetBlockCount() == 0) {
        textRenderer->RenderText(youWinText, x, y, scaleGameOver, glm::vec3(0.0f, 1.0f, 0.0f));
    }

    x = (resolution.x - finalScoreText.size() * 10.0f * scaleFinalScore) / 2.0f;
    y += 65.0f;

    textRenderer->RenderText(finalScoreText, x, y, scaleFinalScore, glm::vec3(1.0f, 1.0f, 1.0f));
}

void ArcadeMachine::computeShakeOffset(float deltaTimeSeconds)
{
    shakeOffset.x = 0.0f;
    shakeOffset.y = 0.0f;

    if (game.GetCameraShake().active) {
        float magnitude = game.GetCameraShake().magnitude;
        shakeOffset.x = ((rand() % 1000) / 1000.0f * 2 - 1) * magnitude;
        shakeOffset.y = ((rand() % 1000) / 1000.0f * 2 - 1) * magnitude;

        game::Game::CameraShake shake = game.GetCameraShake();

        shake.duration -= deltaTimeSeconds;
        game.SetCameraShake(shake);

        if (shake.duration <= 0.0f) {
            shake.active = false;
            game.SetCameraShake(shake);
        }

    }
}

void ArcadeMachine::Init()
{
    glm::ivec2 resolution = window->GetResolution();
    auto camera = GetSceneCamera();
    camera->SetOrthographic(0, (float)resolution.x, 0, (float)resolution.y, 0.01f, 400);
    camera->SetPosition(glm::vec3(0, 0, 50));
    camera->SetRotation(glm::vec3(0, 0, 0));
    camera->Update();
    GetCameraInput()->SetActive(false);

    textRenderer = new gfxc::TextRenderer(window->props.selfDir, resolution.x, resolution.y);
    textRenderer->Load(PATH_JOIN(window->props.selfDir, RESOURCE_PATH::FONTS, "Hack-Bold.ttf"), 18);

    editor = editor::Editor(resolution);
    game = game::Game(resolution);

    this->meshInit(resolution);

    isDragging = false;
    startGame = false;
}


void ArcadeMachine::FrameStart()
{
    // Clears the color buffer (using the previously set color) and depth buffer
    glClearColor(0, 0, 0, 1);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glm::ivec2 resolution = window->GetResolution();
    // Sets the screen area where to draw
    glViewport(0, 0, resolution.x, resolution.y);
}


void ArcadeMachine::Update(float deltaTimeSeconds)
{
    if (game.IsGameOver()) {
        this->renderGameOver();
    } else if (!startGame) {
        this->renderBlockAtCursor();
        this->renderEditorLayout(window->GetResolution());
        this->renderEditorGrid(window->GetResolution());
        this->renderEditorBar(window->GetResolution());
        this->renderEditorStartButton(window->GetResolution());
        this->renderEditorBlock(window->GetResolution());
    } else {
        this->computeShakeOffset(deltaTimeSeconds);
        game.UpdateAnimations(deltaTimeSeconds);
        this->renderGameBricks(window->GetResolution());
        this->renderGamePaddle(window->GetResolution());
        this->renderGameHUD();
        game.UpdateBall(deltaTimeSeconds, window->GetResolution().x, window->GetResolution().y);
        game.CheckCollisionBricks(deltaTimeSeconds, window->GetResolution().x, window->GetResolution().y);
        game.CheckCollisionPaddle(deltaTimeSeconds, window->GetResolution().x, window->GetResolution().y);
        this->renderGameBall();
    }
}


void ArcadeMachine::FrameEnd()
{
}



void ArcadeMachine::OnInputUpdate(float deltaTime, int mods)
{
    float paddleBlockWidth = game.GetPaddleBlockWidth();

    float paddleSpeed = game.GetPaddleSpeed();
    glm::ivec2 resolution = window->GetResolution();
    float paddleWidth = editor.GetPaddleWidth(paddleBlockWidth);

    float paddlePos = game.GetPaddlePos();

    if (window->KeyHold(GLFW_KEY_RIGHT)) {
        float paddlePos = game.GetPaddlePos();
        game.SetPaddlePos(paddlePos + deltaTime * paddleSpeed);

        // don't go out of bounds
        if (paddlePos + deltaTime * paddleSpeed + paddleWidth > resolution.x) {
            game.SetPaddlePos(resolution.x - paddleWidth);
        }
    }

    if (window->KeyHold(GLFW_KEY_LEFT)) {
        float paddlePos = game.GetPaddlePos();
        game.SetPaddlePos(paddlePos - deltaTime * paddleSpeed);

        if (paddlePos - deltaTime * paddleSpeed < 0) {
            game.SetPaddlePos(0);
        }
    }

    if (game.IsBallStuckToPaddle()) {
        glm::vec2 ballPos;
        ballPos.x = paddlePos + paddleWidth / 2.0f;
        ballPos.y = game.GetPaddleHeight() + game.GetBallRadius() + 15.0f;

        game.SetBallPos(ballPos);
    }
}


void ArcadeMachine::OnKeyPress(int key, int mods)
{
    if (key == GLFW_KEY_SPACE) {
        game.SetBallStuckToPaddle(false);
    }
}


void ArcadeMachine::OnKeyRelease(int key, int mods)
{
    // Add key release event
}


void ArcadeMachine::OnMouseMove(int mouseX, int mouseY, int deltaX, int deltaY)
{
}


void ArcadeMachine::OnMouseBtnPress(int mouseX, int mouseY, int button, int mods)
{
    if (button == GLFW_MOUSE_BUTTON_RIGHT) {
        glm::ivec2 resolution = window->GetResolution();
        float panelWidth = editor.GetPanelWidth();
        float shipBlockWidth = editor.GetShipBlockWidth();
        float panelHeight = editor.GetPanelHeight();
        float gridHeight = editor.GetGridHeight();
        int auxMouseY = resolution.y - mouseY;

        if (mouseX >= panelWidth / 2 - 30 && mouseX <= panelWidth / 2 - 30 + shipBlockWidth
            && auxMouseY >= panelHeight + panelHeight / 2 - 30
            && auxMouseY <= panelHeight + panelHeight / 2 - 30 + shipBlockWidth) {
            isDragging = true;
        }

        int startX = panelWidth + 10 * shipBlockWidth + 11 * 30;
        int startY = 10 + gridHeight + 45;


        // start button
        if ((mouseX >= startX && mouseX <= startX + shipBlockWidth)
            && (auxMouseY >= startY && auxMouseY <= startY + shipBlockWidth)
            && editor.isShipValid()) {

            glm::vec3 corner = glm::vec3(0, 0, 0);
            float paddleBlockWidth = game.GetPaddleBlockWidth();
            Mesh* paddle = obj2D::CreatePaddleFromGrid("paddle", corner, paddleBlockWidth, glm::vec3(1, 1, 1), editor.GetGrid());
            AddMeshToList(paddle);

            float paddleWidth = editor.GetPaddleWidth(game.GetPaddleBlockWidth());
            float paddleHeight = editor.GetPaddleHeight(game.GetPaddleBlockWidth());

            game.SetPaddleWidth(paddleWidth);
            game.SetPaddleHeight(paddleHeight);

            game.SetPaddlePos(resolution.x / 2 - paddleWidth / 2);

            glm::vec2 ballPos;
            ballPos.x = game.GetPaddlePos() + game.GetPaddleWidth() / 2;
            ballPos.y = game.GetPaddleHeight() + game.GetBallRadius() + 10;
            game.SetBallPos(ballPos);

            startGame = true;
        }
    }

    if (button == GLFW_MOUSE_BUTTON_MIDDLE) {
        glm::ivec2 resolution = window->GetResolution();
        float panelWidth = editor.GetPanelWidth();
        float gridHeight = editor.GetGridHeight();
        float shipBlockWidth = editor.GetShipBlockWidth();
        int auxMouseY = resolution.y - mouseY;

        int startX = panelWidth + 10;
        int startY = 10 + gridHeight;

        if ((mouseX >= startX && mouseX <= startX + 16 * shipBlockWidth)
            && (auxMouseY <= startY && auxMouseY >= startY - 9 * shipBlockWidth)) {

            editor.RemoveBlock((mouseX - startX) / shipBlockWidth, (startY - auxMouseY) / shipBlockWidth);
        }
    }
}


void ArcadeMachine::OnMouseBtnRelease(int mouseX, int mouseY, int button, int mods)
{
    if (button == GLFW_MOUSE_BUTTON_RIGHT && isDragging) {
        isDragging = false;

        glm::ivec2 resolution = window->GetResolution();
        int panelWidth = editor.GetPanelWidth();
        int gridHeight = editor.GetGridHeight();
        int shipBlockWidth = editor.GetShipBlockWidth();
        int auxMouseY = resolution.y - mouseY;

        int startX = panelWidth + 10;
        int startY = 10 + gridHeight;

        if (mouseX >= startX
            && mouseX <= startX + 16 * shipBlockWidth
            && auxMouseY <= startY
            && auxMouseY >= startY - 9 * shipBlockWidth) {

            editor.PlaceBlock((mouseX - startX) / shipBlockWidth, (startY - auxMouseY) / shipBlockWidth);
        }
    }
}


void ArcadeMachine::OnMouseScroll(int mouseX, int mouseY, int offsetX, int offsetY)
{
}


void ArcadeMachine::OnWindowResize(int width, int height)
{
}
