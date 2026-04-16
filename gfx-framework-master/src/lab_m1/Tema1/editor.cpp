#include <vector>
#include <queue>

#include "lab_m1/Tema1/editor.h"

using namespace editor;

Editor::Editor()
{
}

Editor::Editor(glm::ivec2 resolution)
{
	width = 16;
	height = 9;

	grid = std::vector<std::vector<BlockType>>(height, std::vector<BlockType>(width, BlockType::Empty));

	blockCount = 0;

	panelWidth = 280;
	panelHeight = resolution.y / 3 - 1;
	windowWidth = resolution.x - 1;
	windowHeight = resolution.y - 1;
	gridWidth = resolution.x - 300;
	gridHeight = resolution.y - 160;
	blockWidth = 40;
	barBlockWidth = 60;
	shipBlockWidth = 60;
}

float Editor::GetPaddleWidth(float blockWidth)
{
	int rows = height;
	int cols = width;

	int minCol = cols;
	int maxCol = 0;

	for (int i = 0; i < rows; i++) {
		for (int j = 0; j < cols; j++) {
			if (grid[i][j] == editor::BlockType::Block) {
				minCol = std::min(minCol, j);
				maxCol = std::max(maxCol, j);
			}
		}
	}

	return (maxCol - minCol + 1) * blockWidth;
}

float Editor::GetPaddleHeight(float blockWidth)
{
	int rows = height;
	int cols = width;

	int minRow = rows;
	int maxRow = 0;

	for (int i = 0; i < rows; i++) {
		for (int j = 0; j < cols; j++) {
			if (grid[i][j] == editor::BlockType::Block) {
				minRow = std::min(minRow, i);
				maxRow = std::max(maxRow, i);
			}
		}
	}

	return (maxRow - minRow + 1) * blockWidth;
}

void Editor::PlaceBlock(int x, int y)
{
	if (grid[y][x] == BlockType::Empty) {
		blockCount++;
	}

	grid[y][x] = BlockType::Block;
}

void Editor::RemoveBlock(int x, int y)
{
	if (grid[y][x] == BlockType::Block) {
		blockCount--;
	}

	grid[y][x] = BlockType::Empty;
}

bool Editor::isShipValid()
{
	// must have at least one block
	if (blockCount == 0) {
		return false;
	}

	// must not use more than 10 blocks
	if (blockCount > 10) {
		return false;
	}

	// check with BFS if the ship is composed of a single component

	std::vector<std::vector<bool>> visited(height, std::vector<bool>(width, false));

	int dRow[4] = { -1, 0, 1, 0 };
	int dCol[4] = { 0, 1, 0, -1 };

	int startRow = -1;
	int startCol = -1;

	for (int i = 0; i < height; i++) {
		for (int j = 0; j < width; j++) {
			if (grid[i][j] == editor::BlockType::Block) {
				startRow = i;
				startCol = j;
				break;
			}
		}
	}

	std::queue<std::pair<int, int>> q;
	q.push({ startRow, startCol });
	visited[startRow][startCol] = true;

	while (!q.empty()) {
		std::pair<int, int> cell = q.front();
		q.pop();

		for (int i = 0; i < 4; i++) {
			int nx = cell.first + dRow[i];
			int ny = cell.second + dCol[i];

			if (nx >= 0 && nx < height && ny >= 0 && ny < width
				&& !visited[nx][ny] && grid[nx][ny] == editor::BlockType::Block) {
				visited[nx][ny] = true;
				q.push({ nx, ny });
			}
		}
	}

	for (int i = 0; i < height; i++) {
		for (int j = 0; j < width; j++) {
			if (grid[i][j] == editor::BlockType::Block
				&& !visited[i][j]) {
				return false;
			}
		}
	}

	return true;
}