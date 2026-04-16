#include "obj2D.h"

#include <vector>

#include "core/engine.h"
#include "utils/gl_utils.h"


Mesh* obj2D::CreateSquare(
    const std::string& name,
    glm::vec3 leftBottomCorner,
    float width,
    glm::vec3 color)
{
    glm::vec3 corner = leftBottomCorner;

    std::vector<VertexFormat> vertices =
    {
        VertexFormat(corner, color),
        VertexFormat(corner + glm::vec3(width, 0, 0), color),
        VertexFormat(corner + glm::vec3(width, width, 0), color),
        VertexFormat(corner + glm::vec3(0, width, 0), color)
    };

    Mesh* square = new Mesh(name);
    std::vector<unsigned int> indices = { 0, 1, 2, 3, 0, 2 };


    square->InitFromData(vertices, indices);
    return square;
}

Mesh* obj2D::CreateRectangle(
    const std::string& name,
    glm::vec3 leftBottomCorner,
    float width,
    float height,
    glm::vec3 color)
{
    glm::vec3 corner = leftBottomCorner;

    std::vector<VertexFormat> vertices =
    {
        VertexFormat(corner, color),
        VertexFormat(corner + glm::vec3(width, 0, 0), color),
        VertexFormat(corner + glm::vec3(width, height, 0), color),
        VertexFormat(corner + glm::vec3(0, height, 0), color)
    };

    Mesh* rectangle = new Mesh(name);
    std::vector<unsigned int> indices = { 0, 1, 2, 3 };


    rectangle->SetDrawMode(GL_LINE_LOOP);


    rectangle->InitFromData(vertices, indices);
    return rectangle;
}

Mesh* obj2D::CreateStartButton(
    const std::string& name,
    glm::vec3 leftBottomCorner,
    float width,
    glm::vec3 color)
{
    glm::vec3 corner = leftBottomCorner;

    std::vector<VertexFormat> vertices =
    {
        VertexFormat(corner, color),
        VertexFormat(corner + glm::vec3(width, 0, 0), color),
        VertexFormat(corner + glm::vec3(width, width, 0), color),
        VertexFormat(corner + glm::vec3(0, width, 0), color)
    };

    Mesh* startButton = new Mesh(name);
    std::vector<unsigned int> indices = { 0, 1, 3, 3, 0, 2 };

    startButton->InitFromData(vertices, indices);
    return startButton;
}

Mesh* obj2D::CreateShipBlock(
    const std::string& name,
    glm::vec3 leftBottomCorner,
    float width,
    glm::vec3 color1,
    glm::vec3 color2)
{
    glm::vec3 corner = leftBottomCorner;

    std::vector<VertexFormat> vertices =
    {
        VertexFormat(corner, color1),
        VertexFormat(corner + glm::vec3(width, 0, 0), color1),
        VertexFormat(corner + glm::vec3(width, width, 0), color1),
        VertexFormat(corner + glm::vec3(0, width, 0), color1),
        // extra vertex to get specific gray color
        VertexFormat(corner + glm::vec3(width / 2, width/ 2, 0), color2)
    };

    Mesh* shipBlock = new Mesh(name);
    std::vector<unsigned int> indices =
    {
        4, 3, 0,
        4, 0, 1,
        4, 1, 2,
        4, 2, 3
    };

    shipBlock->InitFromData(vertices, indices);
    return shipBlock;
}

Mesh* obj2D::CreateBrick(
    const std::string& name,
    glm::vec3 leftBottomCorner,
    float width,
    float height,
    glm::vec3 color)
{
    glm::vec3 corner = leftBottomCorner;

    std::vector<VertexFormat> vertices =
    {
        VertexFormat(corner, color),
        VertexFormat(corner + glm::vec3(width, 0, 0), color),
        VertexFormat(corner + glm::vec3(width, height, 0), color),
        VertexFormat(corner + glm::vec3(0, height, 0), color)
    };

    Mesh* brick = new Mesh(name);
    std::vector<unsigned int> indices = { 0, 1, 2, 3, 0, 2 };


    brick->InitFromData(vertices, indices);
    return brick;
}

Mesh* obj2D::CreatePaddleFromGrid(
    const std::string& name,
    glm::vec3 leftBottomCorner,
    float width,
    glm::vec3 color,
    std::vector<std::vector<editor::BlockType>> grid)
{
    glm::vec3 corner = leftBottomCorner;

    int rows = grid.size();
    int cols = grid[0].size();

    int minRow = rows;
    int maxRow = 0;
    int minCol = cols;
    int maxCol = 0;

    for (int j = 0; j < rows; j++) {
        for (int i = 0; i < cols; i++) {
            if (grid[j][i] == editor::BlockType::Block) {
                minRow = std::min(minRow, j);
                maxRow = std::max(maxRow, j);
                minCol = std::min(minCol, i);
                maxCol = std::max(maxCol, i);
            }
        }
    }

    std::vector<VertexFormat> vertices;
    std::vector<unsigned int> indices;
    unsigned int idx = 0;

    for (int i = minRow; i <= maxRow; i++) {
        for (int j = minCol; j <= maxCol; j++) {
            if (grid[i][j] == editor::BlockType::Block) {
                float x = (j - minCol) * width;
                float y = (maxRow - i) * width;

                vertices.push_back(VertexFormat(glm::vec3(x, y, 0), color));
                vertices.push_back(VertexFormat(glm::vec3(x + width, y, 0), color));
                vertices.push_back(VertexFormat(glm::vec3(x + width, y + width, 0), color));
                vertices.push_back(VertexFormat(glm::vec3(x, y + width, 0), color));

                indices.push_back(idx + 1);
                indices.push_back(idx + 2);
                indices.push_back(idx);

                indices.push_back(idx + 3);
                indices.push_back(idx);
                indices.push_back(idx + 2);

                idx += 4;
            }
        }
    }

    Mesh* paddle = new Mesh(name);
    paddle->InitFromData(vertices, indices);

    return paddle;
}

Mesh* obj2D::CreateBall(
    const std::string& name,
    glm::vec3 center,
    float radius,
    glm::vec3 color)
{
    int numTriangles = 50;
    constexpr float pi = glm::pi<float>();

    std::vector<VertexFormat> vertices;
    std::vector<unsigned int> indices;

    vertices.push_back(VertexFormat(center, color));

    for (int i = 0; i <= numTriangles; i++) {
        float angle = (float)i / numTriangles * 2.0f * pi;

        float x = center.x + radius * cos(angle);
        float y = center.y + radius * sin(angle);

        vertices.push_back(VertexFormat(glm::vec3(x, y, 0), color));
    }

    for (int i = 1; i <= numTriangles; i++) {
        indices.push_back(0);
        indices.push_back(i);
        indices.push_back(i + 1);
    }

    indices.push_back(0);
    indices.push_back(numTriangles + 1);
    indices.push_back(1);

    Mesh* ball = new Mesh(name);
    ball->InitFromData(vertices, indices);

    return ball;
}
