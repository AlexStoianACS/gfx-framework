#include "lab_m1/Tema2/TrainGeeks.h"

#include <vector>
#include <string>
#include <iostream>

using namespace std;
using namespace m1;


/*
 *  To find out more about `FrameStart`, `Update`, `FrameEnd`
 *  and the order in which they are called, see `world.cpp`.
 */


TrainGeeks::TrainGeeks()
{
}


TrainGeeks::~TrainGeeks()
{
}

// used to determine rail position and orientation relative to it's neighbor
glm::vec3 TrainGeeks::GetBoundaryPoint(glm::ivec2 current, glm::ivec2 neighbor, float CELL_SIZE, float offset) {

    float centerX = current.y * CELL_SIZE - offset;
    float centerZ = current.x * CELL_SIZE - offset;
    glm::vec3 center = glm::vec3(centerX, 0, centerZ);

    float halfSize = CELL_SIZE / 2.0f;

    if (neighbor.x < current.x) {
        return center + glm::vec3(0, 0, -halfSize);
    }
    if (neighbor.x > current.x) {
        return center + glm::vec3(0, 0, halfSize);
    }
    if (neighbor.y > current.y) {
        return center + glm::vec3(halfSize, 0, 0);
    }
    if (neighbor.y < current.y) {
        return center + glm::vec3(-halfSize, 0, 0);
    }

    return center;
}


void TrainGeeks::Init()
{
    isGameOver = false;
    train1WaitTimer = 0.0f;
    train2WaitTimer = 0.0f;

    // set camera up

    camera = new implemented::ViewCamera();
    camera->Set(glm::vec3(0, 2, 3.5f), glm::vec3(0, 1, 0), glm::vec3(0, 1, 0));
    useTPP = true;

    damageTimer = 0.0f;
    float animationTime = 0.0f;

    Shader* shader = new Shader("TrainShader");
    shader->AddShader(PATH_JOIN(window->props.selfDir, SOURCE_PATH::M1, "Tema2", "shaders", "VertexShader.glsl"), GL_VERTEX_SHADER);
    shader->AddShader(PATH_JOIN(window->props.selfDir, SOURCE_PATH::M1, "Tema2", "shaders", "FragmentShader.glsl"), GL_FRAGMENT_SHADER);
    shader->CreateAndLink();
    shaders[shader->GetName()] = shader;
    
    projectionMatrix = glm::perspective(RADIANS(60), window->props.aspectRatio, 0.01f, 200.0f);

    // define base meshes for game objects

    {
        vector<VertexFormat> vertices
        {
            VertexFormat(glm::vec3(-0.5, -0.5,  0.5), glm::vec3(0, 0, 1), glm::vec3(0.2, 0.8, 0.6)),
            VertexFormat(glm::vec3(0.5, -0.5,  0.5), glm::vec3(0, 0, 1), glm::vec3(0.2, 0.8, 0.6)),
            VertexFormat(glm::vec3(0.5,  0.5,  0.5), glm::vec3(0, 0, 1), glm::vec3(0.2, 0.8, 0.6)),
            VertexFormat(glm::vec3(-0.5,  0.5,  0.5), glm::vec3(0, 0, 1), glm::vec3(0.2, 0.8, 0.6)),

            VertexFormat(glm::vec3(-0.5, -0.5, -0.5), glm::vec3(0, 0, -1), glm::vec3(0.2, 0.8, 0.6)),
            VertexFormat(glm::vec3(0.5, -0.5, -0.5), glm::vec3(0, 0, -1), glm::vec3(0.2, 0.8, 0.6)),
            VertexFormat(glm::vec3(0.5,  0.5, -0.5), glm::vec3(0, 0, -1), glm::vec3(0.2, 0.8, 0.6)),
            VertexFormat(glm::vec3(-0.5,  0.5, -0.5), glm::vec3(0, 0, -1), glm::vec3(0.2, 0.8, 0.6)),
        };

        vector<unsigned int> indices =
        {
            0, 1, 2,
            2, 3, 0,

            1, 5, 6,
            6, 2, 1,

            5, 4, 7,
            7, 6, 5,

            4, 0, 3,
            3, 7, 4,

            3, 2, 6,
            6, 7, 3,

            4, 5, 1,
            1, 0, 4
        };

        CreateMesh("cube", vertices, indices);
    }

    {
        vector<VertexFormat> vertices;
        vector<unsigned int> indices;

        int numSegments = 32;
        float radius = 0.5f;
        float height = 1.0f;

        // top circle
        for (int i = 0; i < numSegments; i++)
        {
            float theta = 2.0f * 3.14f * float(i) / float(numSegments);
            float x = radius * cosf(theta);
            float z = radius * sinf(theta);

            vertices.push_back(VertexFormat(glm::vec3(x, height / 2.0f, z), glm::vec3(0, 1, 0), glm::vec3(0.5f)));
        }

        // bottom circle
        for (int i = 0; i < numSegments; i++)
        {
            float theta = 2.0f * 3.14f * float(i) / float(numSegments);
            float x = radius * cosf(theta);
            float z = radius * sinf(theta);

            vertices.push_back(VertexFormat(glm::vec3(x, -height / 2.0f, z), glm::vec3(0, -1, 0), glm::vec3(0.5f)));
        }

        // center points to close the cylinder
        vertices.push_back(VertexFormat(glm::vec3(0, height / 2.0f, 0), glm::vec3(0, 1, 0), glm::vec3(0.5f)));
        vertices.push_back(VertexFormat(glm::vec3(0, -height / 2.0f, 0), glm::vec3(0, -1, 0), glm::vec3(0.5f)));

        for (int i = 0; i < numSegments; i++)
        {
            int next = (i + 1) % numSegments;

            // side faces
            indices.push_back(i);
            indices.push_back(i + numSegments);
            indices.push_back(next + numSegments);

            indices.push_back(i);
            indices.push_back(next + numSegments);
            indices.push_back(next);

            // top cap
            indices.push_back(2 * numSegments);
            indices.push_back(next);
            indices.push_back(i);

            // bottom cap
            indices.push_back(2 * numSegments + 1);
            indices.push_back(i + numSegments);
            indices.push_back(next + numSegments);
        }

        CreateMesh("cylinder", vertices, indices);
    }

    {
        vector<VertexFormat> vertices
        {
            VertexFormat(glm::vec3(3, 5,  0), glm::vec3(0, 1, 1), glm::vec3(0.2, 0.8, 0.6)),
            VertexFormat(glm::vec3(6, 2,  0), glm::vec3(0, 1, 1), glm::vec3(0.2, 0.8, 0.6)),
            VertexFormat(glm::vec3(1, 2,  0), glm::vec3(0, 1, 1), glm::vec3(0.2, 0.8, 0.6)),
            VertexFormat(glm::vec3(3, 2,  6), glm::vec3(0, 1, 1), glm::vec3(0.2, 0.8, 0.6)),

        };

        vector<unsigned int> indices =
        {
            3, 0, 2,
            3, 2, 1,
            3, 1, 0,
            0, 1, 2,
        };

        meshes["tetra"] = new Mesh("generated tetra");
        meshes["tetra"]->InitFromData(vertices, indices);

        CreateMesh("tetra", vertices, indices);
    }

    // map layout (0 = grass, 1 = water, 2 = mountain)
    std::vector<std::vector<int>> mapLayout =
    {
        {0, 0, 0, 0, 0, 0, 0, 0, 1, 1},
        {0, 2, 2, 2, 2, 0, 0, 0, 1, 0},
        {0, 2, 2, 2, 2, 0, 0, 1, 1, 0},
        {0, 2, 2, 2, 2, 0, 0, 1, 0, 0},
        {0, 2, 2, 2, 2, 0, 0, 1, 0, 0},
        {0, 0, 0, 0, 0, 0, 1, 1, 0, 0},
        {0, 0, 0, 0, 0, 1, 1, 0, 0, 0},
        {0, 0, 0, 0, 0, 1, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 1, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0}
    };


    float CELL_SIZE = 4.0f;
    int GRID_ROWS = 10;
    int GRID_COLS = 10;

    // offset relative to world center point
    float offset = (GRID_COLS * CELL_SIZE) / 2.0f - (CELL_SIZE / 2.0f);

    for (int row = 0; row < GRID_ROWS; row++)
    {
        for (int col = 0; col < GRID_COLS; col++)
        {
            int typeIndex = mapLayout[row][col];
            TerrainType type;

            if (typeIndex == 1)
            {
                type = TerrainType::WATER;
            }
            else if (typeIndex == 2)
            {
                type = TerrainType::MOUNTAIN;
            }
            else
            {
                type = TerrainType::PLAIN;
            }

            // position of quad
            float x = col * CELL_SIZE - offset;
            float z = row * CELL_SIZE - offset;
            glm::vec3 pos(x, -0.1f, z);

            Terrain* quad = new Terrain(pos, type);
            quad->mesh = meshes["cube"];
            quad->shader = shaders["TrainShader"];

            terrain.push_back(quad);
        }
    }

    // path formed by the railway
    std::vector<glm::ivec2> gridPath = {
        {1, 1}, {2, 1}, {3, 1}, {4, 1}, {5, 1},
        {6, 1}, {7, 1}, {7, 2}, {7, 3}, {7, 4},
        {7, 5}, {7, 6}, {7, 7}, {7, 8}, {6, 8},
        {5, 8}, {4, 8}, {3, 8},{3, 7}, {3, 6},
        {3, 5},{3, 4}, {3, 3}, {3, 2},{2, 2},
        {1, 2}
    };

    

    // build railway
    for (int i = 0; i < gridPath.size(); i++)
    {
        glm::ivec2 currIndex = gridPath[i];

     
        glm::ivec2 prevIndex = gridPath[(i - 1 + gridPath.size()) % gridPath.size()];
        glm::ivec2 nextIndex = gridPath[(i + 1) % gridPath.size()];

      
        glm::vec3 pStart = GetBoundaryPoint(currIndex, prevIndex, CELL_SIZE, offset);
        glm::vec3 pEnd = GetBoundaryPoint(currIndex, nextIndex, CELL_SIZE, offset);

       
        RailType rType;
        int terrainVal = mapLayout[currIndex.x][currIndex.y]; 

        if (terrainVal == 1)
        {
            rType = RailType::BRIDGE;
        }
        else if (terrainVal == 2)
        {
            rType = RailType::TUNNEL;
        }
        else
        {
            rType = RailType::NORMAL;
        }

 
        Rail* r = new Rail(pStart, pEnd, rType);
        r->mesh = meshes["cube"];
        r->shader = shaders["TrainShader"];

        if (currIndex.x == 3 && currIndex.y == 3)
        {
            r->station = 1;
        }
        else if (currIndex.x == 7 && currIndex.y == 3)
        {
            r->station = 2;
        }
        else if (currIndex.x == 4 && currIndex.y == 8)
        {
            r->station = 3;
        }

        tracks.push_back(r);
    }

  
    for (int i = 0; i < tracks.size(); i++) {
        tracks[i]->next = tracks[(i + 1) % tracks.size()];
    }


    // define stations

    glm::vec3 cellPos;
    float x, z;

    x = 3 * CELL_SIZE - offset;
    z = 3 * CELL_SIZE - offset;
    cellPos = glm::vec3(x, 0.5f, z);
    cellPos.z -= 1;
    cellPos.y = -1.2;

    Station* s1 = new Station(cellPos, glm::vec3(0.8f, 0.2f, 0.2f), glm::vec3(0.4f, 0.6f, 0.5f));
    s1->mesh = meshes["tetra"];
    s1->shader = shaders["TrainShader"];
    stations.push_back(s1);


    x = 3 * CELL_SIZE - offset;
    z = 7 * CELL_SIZE - offset;
    cellPos = glm::vec3(x, 0.5f, z);

    Station* s2 = new Station(cellPos, glm::vec3(0.9f, 0.6f, 0.1f), glm::vec3(3.0f, 1.5f, 2.0f)); 
    s2->mesh = meshes["cube"];       
    s2->shader = shaders["TrainShader"];
    stations.push_back(s2);


    x = 8 * CELL_SIZE - offset;
    z = 4 * CELL_SIZE - offset;
    cellPos = glm::vec3(x, 0.5f, z);

    Station* s3 = new Station(cellPos, glm::vec3(0.2f, 0.4f, 0.9f), glm::vec3(1.5f, 4.0f, 1.5f));
    s3->mesh = meshes["cylinder"];
    s3->shader = shaders["TrainShader"];
    stations.push_back(s3);

    // define trains and trolley

    train1 = new Train(gridPath, 15.0f);
    train1->SetRandomDestination(3);

    train2 = new Train(gridPath, 5.0f);
    train2->SetRandomDestination(3);

    trolley = new Trolley(glm::vec3(0, -0.15f, 5.0f));
}



void TrainGeeks::CreateMesh(const char* name, const std::vector<VertexFormat>& vertices, const std::vector<unsigned int>& indices)
{
    unsigned int VAO = 0;

    glGenVertexArrays(1, &VAO);
    glBindVertexArray(VAO);


    GLuint VBO_ID;

    glGenBuffers(1, &VBO_ID);
    glBindBuffer(GL_ARRAY_BUFFER, VBO_ID);


    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices[0]) * vertices.size(), &vertices[0], GL_STATIC_DRAW);


    unsigned int IBO = 0;

    glGenBuffers(1, &IBO);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, IBO);



    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices[0]) * indices.size(), &indices[0], GL_STATIC_DRAW);

    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(VertexFormat), 0);

    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(VertexFormat), (void*)(sizeof(glm::vec3)));

    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(VertexFormat), (void*)(2 * sizeof(glm::vec3)));

    glEnableVertexAttribArray(3);
    glVertexAttribPointer(3, 3, GL_FLOAT, GL_FALSE, sizeof(VertexFormat), (void*)(2 * sizeof(glm::vec3) + sizeof(glm::vec2)));

    glBindVertexArray(0);

    meshes[name] = new Mesh(name);
    meshes[name]->InitFromBuffer(VAO, static_cast<unsigned int>(indices.size()));
}

void TrainGeeks::FrameStart()
{
    glClearColor(0, 0, 0, 1);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glm::ivec2 resolution = window->GetResolution();

    glViewport(0, 0, resolution.x, resolution.y);
}

void TrainGeeks::RenderScene(glm::mat4 viewMatrix, glm::mat4 projectionMatrix)
{

    for (auto quad : terrain) {
        quad->RenderMesh(viewMatrix, projectionMatrix);
    }

    for (auto rail : tracks) {
        rail->RenderMesh(viewMatrix, projectionMatrix);
    }

    for (auto& station : stations) {
        station->RenderMesh(viewMatrix, projectionMatrix);
    }

    train1->Render(shaders["TrainShader"], viewMatrix, projectionMatrix, meshes);
    train2->Render(shaders["TrainShader"], viewMatrix, projectionMatrix, meshes);

    trolley->RenderComposite(shaders["TrainShader"], viewMatrix, projectionMatrix, meshes);
}

void TrainGeeks::Update(float deltaTimeSeconds)
{

    // check if game is over

    if (isGameOver)
    {
        return;
    }

    // check how many rail segments are damaged

    int damagedCount = 0;
    for (auto* rail : tracks) {
        if (rail->isDamaged)
        {
            damagedCount++;
        }
    }

    if (damagedCount > tracks.size() / 2)
    {
        isGameOver = true;
        cout << "GAME OVER!" << endl << "TOO MANY RAILS HAVE BEEN DAMAGED !";
    }

    // update trains and check for how long have they been stuck at a broken rail segment

    train1->Update(deltaTimeSeconds, tracks);

    if (train1->isBlocked)
    {
        train1WaitTimer += deltaTimeSeconds;

        if (train1WaitTimer > MAX_WAIT_TIME)
        {
            isGameOver = true;
            cout << "GAME OVER!" << endl << "TRAIN 1 HAS BEEN STUCK FOR TOO LONG !";
        }
    }
    else
    {
        train1WaitTimer = 0.0f;
    }

    train2->Update(deltaTimeSeconds, tracks);

    if (train2->isBlocked)
    {
        train2WaitTimer += deltaTimeSeconds;

        if (train2WaitTimer > MAX_WAIT_TIME)
        {
            isGameOver = true;
            cout << "GAME OVER!" << endl << "TRAIN 2 HAS BEEN STUCK FOR TOO LONG !";
        }
    }
    else
    {
        train2WaitTimer = 0.0f;
    }

    // damage random track

    damageTimer += deltaTimeSeconds;

    if (damageTimer > 3.0f)
    {
        damageTimer = 0;

        int randomIndex = rand() % tracks.size();

        if (!tracks[randomIndex]->isDamaged)
        {
            tracks[randomIndex]->isDamaged = true;
        }
    }

 
    // define third person camera

    float distanceBehind = 4.0f;
    float height = 2.5f;

    glm::vec3 forwardVector = glm::normalize(glm::vec3(sin(trolley->rotation.y), 0, cos(trolley->rotation.y)));
    glm::vec3 newCameraPos = trolley->position - (forwardVector * distanceBehind) + glm::vec3(0, height, 0);
    glm::vec3 targetPos = trolley->position + glm::vec3(0, 1.0f, 0);

    if (useTPP)
    {
        camera->Set(newCameraPos, targetPos, glm::vec3(0, 1, 0));
    }

    trolley->Update(deltaTimeSeconds);

    RenderScene(camera->GetViewMatrix(), projectionMatrix);

    // minimap implementation

    // save current state of the camera and projection matrix
    glm::vec3 savedPos = camera->position;
    glm::vec3 savedFwd = camera->forward;
    glm::vec3 savedUp = camera->up;
    glm::vec3 savedRight = camera->right;
    glm::mat4 savedProj = projectionMatrix;

    // set viewport size
    glm::ivec2 res = window->GetResolution();
    glViewport(0, 0, res.x / 3, res.y / 3);

    // clear depth buffer
    glClear(GL_DEPTH_BUFFER_BIT);

    // set camera above the map
    camera->Set(glm::vec3(0, 50, 0), glm::vec3(0, 0, 0), glm::vec3(0, 0, -1));

    // use ortographic camera
    float mapSize = 25.0f;
    projectionMatrix = glm::ortho(-mapSize, mapSize, -mapSize, mapSize, 0.1f, 100.0f);

    // render scene, again
    RenderScene(camera->GetViewMatrix(), projectionMatrix);

    // restore previous settings
    camera->Set(savedPos, savedPos + savedFwd, savedUp);
    camera->right = savedRight;

    projectionMatrix = savedProj;

    glViewport(0, 0, res.x, res.y);
}


void TrainGeeks::FrameEnd()
{
    // DrawCoordinateSystem(camera->GetViewMatrix(), projectionMatrix);
}


/*
 *  These are callback functions. To find more about callbacks and
 *  how they behave, see `input_controller.h`.
 */


void TrainGeeks::OnInputUpdate(float deltaTime, int mods)
{
 
    /*if (window->MouseHold(GLFW_MOUSE_BUTTON_RIGHT))
    {
        float cameraSpeed = 10.0f;

        if (window->KeyHold(GLFW_KEY_W)) {
            camera->TranslateForward(deltaTime * cameraSpeed);
        }

        if (window->KeyHold(GLFW_KEY_A)) {
            camera->TranslateRight(-deltaTime * cameraSpeed);
        }

        if (window->KeyHold(GLFW_KEY_S)) {
            camera->TranslateForward(-deltaTime * cameraSpeed);
        }

        if (window->KeyHold(GLFW_KEY_D)) {
            camera->TranslateRight(deltaTime * cameraSpeed);
        }

        if (window->KeyHold(GLFW_KEY_Q)) {
            camera->TranslateUpward(-deltaTime * cameraSpeed);

        }

        if (window->KeyHold(GLFW_KEY_E)) {
            camera->TranslateUpward(deltaTime * cameraSpeed);

        }
    }*/
    

    // use "tank controls" for the trolley
    
    float moveSpeed = 10.0f * deltaTime;
    float rotateSpeed = 2.0f * deltaTime;

    float dirX = sin(trolley->rotation.y);
    float dirZ = cos(trolley->rotation.y);

    if (window->KeyHold(GLFW_KEY_W))
    {
        trolley->Move(dirX * moveSpeed, dirZ * moveSpeed);
    }
    if (window->KeyHold(GLFW_KEY_S))
    {
        trolley->Move(-dirX * moveSpeed, -dirZ * moveSpeed);
    }

    
    if (window->KeyHold(GLFW_KEY_A))
    {
        trolley->rotation.y += rotateSpeed;
    }
    if (window->KeyHold(GLFW_KEY_D))
    {
        trolley->rotation.y -= rotateSpeed;
    }
        
    
}


void TrainGeeks::OnKeyPress(int key, int mods)
{
    if (key == GLFW_KEY_F)
    {
        trolley->StartRepairAnimation();

        float repairRange = 2.5f;

        for (auto& rail : tracks)
        {
            if (rail->isDamaged)
            {
                if (rail->CheckCollision(trolley, repairRange, repairRange, repairRange))
                {
                    rail->isDamaged = false;
                }
            }
        }
    }
}


void TrainGeeks::OnKeyRelease(int key, int mods)
{
}


void TrainGeeks::OnMouseMove(int mouseX, int mouseY, int deltaX, int deltaY)
{
    /*if (window->MouseHold(GLFW_MOUSE_BUTTON_RIGHT))
    {
        float sensivityOX = 0.001f;
        float sensivityOY = 0.001f;

        camera->RotateFirstPerson_OX(-deltaY * sensivityOY);
        camera->RotateFirstPerson_OY(-deltaX * sensivityOX);
    }*/
}


void TrainGeeks::OnMouseBtnPress(int mouseX, int mouseY, int button, int mods)
{
}


void TrainGeeks::OnMouseBtnRelease(int mouseX, int mouseY, int button, int mods)
{
}


void TrainGeeks::OnMouseScroll(int mouseX, int mouseY, int offsetX, int offsetY)
{
}


void TrainGeeks::OnWindowResize(int width, int height)
{
}
