#pragma once

#include <vector>

#include "utils/glm_utils.h"

namespace game
{
	enum class BlockType
	{
		RedBlock,
		BlueBlock,
		GreenBlock,
		PurpleBlock,
		YellowBlock,
		Empty
	};

	class Game
	{
	public:
		Game();
		Game(glm::ivec2 resolution);

		struct BrickAnimation {
			int row;
			int col;
			float scale;
			BlockType type;
		};

		struct CameraShake {
			bool active = false;
			float duration = 0.0f;
			float magnitude = 5.0f;
		};

		std::vector<std::vector<BlockType>>& GetGrid() { return grid; };
		std::vector<BrickAnimation>& GetAnimations() { return animations; };
		CameraShake GetCameraShake() { return shake; };
		float GetBrickWidth() { return brickWidth; };
		float GetBrickHeight() { return brickHeight; };
		float GetPaddlePos() { return paddlePos; };
		float GetPaddleWidth() { return paddleWidth; };
		float GetPaddleHeight() { return paddleHeight; };
		float GetPaddleSpeed() { return paddleSpeed; };
		float GetPaddleBlockWidth() { return paddleBlockWidth; };
		float GetBallRadius() { return ballRadius; };
		glm::vec2 GetBallPos() { return ballPos; };
		glm::vec2 GetBallVelocity() { return ballVelocity; };
		int GetScore() { return score; };
		int GetLives() { return lives; };
		int GetBlockCount() { return blockCount; };
		bool IsBallStuckToPaddle() { return ballStuckToPaddle; };
		bool IsGameOver() { return gameOver; };

		void SetCameraShake(CameraShake shake) { this->shake = shake; };
		void SetPaddlePos(float pos) { paddlePos = pos; };
		void SetPaddleWidth(float width) { paddleWidth = width; };
		void SetPaddleHeight(float height) { paddleHeight = height; };
		void SetBallPos(glm::vec2 pos) { ballPos = pos; };
		void SetBallVelocity(glm::vec2 velocity) { ballVelocity = velocity; };
		void SetScore(int score) { this->score = score; };
		void SetLives(int lives) { this->lives = lives; };
		void SetBallStuckToPaddle(bool stuck) { ballStuckToPaddle = stuck; };

		void UpdateBall(float deltaTimeSeconds, int windowWidth, int windowHeight);
		void CheckCollisionPaddle(float deltaTimeSeconds, int windowWidth, int windowHeight);
		void CheckCollisionBricks(float deltaTimeSeconds, int windowWidth, int windowHeight);
		void UpdateAnimations(float deltaTimeSeconds);

	private:
		int width;
		int height;
		std::vector<std::vector<BlockType>> grid;

		float brickWidth;
		float brickHeight;

		float paddlePos;
		float paddleSpeed;
		float paddleBlockWidth;
		float paddleWidth;
		float paddleHeight;

		float ballRadius;
		glm::vec2 ballPos;
		glm::vec2 ballVelocity;

		int score;
		int lives;
		int blockCount;

		bool ballStuckToPaddle;
		bool gameOver;

		std::vector<BrickAnimation> animations;
		CameraShake shake;
	};
}