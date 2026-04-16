#pragma once

#include <vector>

#include "utils/glm_utils.h"

namespace editor
{
	enum class BlockType
	{
		Block,
		Empty
	};

	class Editor
	{
	public:
		Editor();
		Editor(glm::ivec2 resolution);
		
		std::vector<std::vector<BlockType>>& GetGrid() { return grid; };
		float GetWidth() { return width; };
		float GetHeight() { return height; };
		int GetBlockCount() { return blockCount; };
		float GetPanelWidth() { return panelWidth; };
		float GetPanelHeight() { return panelHeight; };
		float GetWindowWidth() { return windowWidth; };
		float GetWindowHeight() { return windowHeight; };
		float GetGridWidth() { return gridWidth; };
		float GetGridHeight() { return gridHeight; };
		float GetBlockWidth() { return blockWidth; };
		float GetBarBlockWidth() { return barBlockWidth; };
		float GetShipBlockWidth() { return shipBlockWidth; };
		float GetPaddleWidth(float blockWidth);
		float GetPaddleHeight(float blockWidth);


		void PlaceBlock(int x, int y);
		void RemoveBlock(int x, int y);

		bool isShipValid();

	private:
		int width;
		int height;

		std::vector<std::vector<BlockType>> grid;

		int blockCount;

		float panelWidth;
		float panelHeight;
		float windowWidth;
		float windowHeight;
		float gridWidth;
		float gridHeight;
		float blockWidth;
		float barBlockWidth;
		float shipBlockWidth;
	};
}