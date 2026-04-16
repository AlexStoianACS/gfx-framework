#include <vector>
#include <queue>

#include "lab_m1/Tema1/game.h"

using namespace game;

Game::Game()
{
}

Game::Game(glm::ivec2 resolution)
{
	width = 12;
	height = 5;
	grid = std::vector<std::vector<BlockType>>(height, std::vector<BlockType>(width, BlockType::Empty));

	for (int i = 0; i < height; i++) {
		for (int j = 0; j < width; j++) {
			if (i == 4) {
				grid[i][j] = BlockType::BlueBlock;
			}
			else if (i == 3) {
				grid[i][j] = BlockType::RedBlock;
			}
			else if (i == 2) {
				grid[i][j] = BlockType::PurpleBlock;
			}
			else if (i == 1) {
				grid[i][j] = BlockType::YellowBlock;
			}
			else if (i == 0) {
				grid[i][j] = BlockType::GreenBlock;
			}
		}
	}

	brickWidth = 101;
	brickHeight = 60;

	paddlePos = 0;
	paddleSpeed = 700.0f;
	paddleBlockWidth = 20;
	paddleWidth = 0;
	paddleHeight = 0;

	ballRadius = 10.0f;
	ballPos.x = 0;
	ballPos.y = 0;

	ballVelocity = glm::normalize(glm::vec2(1.0f, 1.0f)) * 500.0f;

	ballStuckToPaddle = true;

	score = 0;
	lives = 3;

	blockCount = width * height;

	gameOver = false;
}

void Game::UpdateBall(float deltaTimeSeconds, int windowWidth, int windowHeight)
{
	if (!ballStuckToPaddle) {
		ballPos += ballVelocity * deltaTimeSeconds;

		// collision with left/right walls
		if (ballPos.x <= 0.0f) {
			ballVelocity.x = -ballVelocity.x;
			ballPos.x = 0.0f;
		}
		else if (ballPos.x + ballRadius * 2 >= windowWidth) {
			ballVelocity.x = -ballVelocity.x;
			ballPos.x = windowWidth - ballRadius * 2;
		}

		// collision with top edge
		if (ballPos.y + ballRadius * 2 >= windowHeight) {
			ballVelocity.y = -ballVelocity.y;
			ballPos.y = windowHeight - ballRadius * 2;
		}

		// collision with bottom edge
		if (ballPos.y <= 0.0f) {

			// lose a life
			lives--;

			if (lives == 0) {
				gameOver = true;
			}

			// reset paddle position and ball velocity for new round
			paddlePos = windowWidth / 2 - paddleWidth / 2;
			ballVelocity = glm::normalize(glm::vec2(1.0f, 1.0f)) * 500.0f;

			ballStuckToPaddle = true;
		}
	}
}

void Game::CheckCollisionPaddle(float deltaTimeSeconds, int windowWidth, int windowHeight)
{
	if (ballStuckToPaddle) {
		return;
	}

	float paddleY = 20.0f;
	float paddleX = paddlePos;
	float paddleW = paddleWidth;
	float paddleH = paddleHeight;

	// edges of the paddle to check collision
	float paddleTop = paddleY + paddleH;
	float paddleLeft = paddleX;
	float paddleRight = paddleX + paddleW;
	float paddleBottom = paddleY;

	float ballCenterX = ballPos.x + ballRadius;
	float ballCenterY = ballPos.y + ballRadius;

	// ball must actually overlap with the paddle
	if (ballCenterX + ballRadius < paddleLeft) return;
	if (ballCenterX - ballRadius > paddleRight) return;
	if (ballCenterY + ballRadius < paddleBottom) return;
	if (ballCenterY - ballRadius > paddleTop) return;

	// ball must be falling down
	if (ballVelocity.y >= 0.0f) {
		return;
	}

	float paddleCenterY = paddleY + paddleH / 2.0f;
	float paddleCenterX = paddleX + paddleW / 2.0f;

	// ball position relative to paddle center
	float relativeY = (ballCenterY - paddleCenterY) / (paddleH / 2.0f);
	float relativeX = (ballCenterX - paddleCenterX) / (paddleW / 2.0f);

	relativeY = glm::clamp(relativeY, -1.0f, 1.0f);
	relativeX = glm::clamp(relativeX, -1.0f, 1.0f);

	float angle = relativeY * glm::radians(45.0f);

	float speed = glm::length(ballVelocity);

	// determine whether the ball goes left or right
	float signX;
	if (relativeX >= 0) {
		signX = 1.0f;
	}
	else {
		signX = -1.0f;
	}

	ballVelocity.x = signX * speed * cos(angle);
	ballVelocity.y = speed * sin(angle);

	if (ballVelocity.y < 0) {
		ballVelocity.y = -ballVelocity.y;
	}

	ballPos.y = paddleTop + 0.1f;
}

void Game::CheckCollisionBricks(float deltaTimeSeconds, int windowWidth, int windowHeight)
{
	int spaceBetween = 5;
	int topOffset = 60;

	int rows = height;
	if (rows == 0) {
		return;
	}
	int cols = width;

	float brickW = brickWidth;
	float brickH = brickHeight;

	// start position of bricks
	float startX = spaceBetween;
	float startY = windowHeight - topOffset - brickH - spaceBetween;

	float r = ballRadius;
	float ballCenterX = ballPos.x + r;
	float ballCenterY = ballPos.y + r;

	for (int i = 0; i < rows; i++) {
		for (int j = 0; j < cols; j++) {

			if (grid[i][j] == BlockType::Empty) {
				continue;
			}

			float brickX = startX + j * (brickW + spaceBetween);
			float brickY = startY - i * (brickH + spaceBetween);

			// edges of the brick to check collision
			float left = brickX;
			float right = brickX + brickW;
			float bottom = brickY;
			float top = brickY + brickH;

			// ball must actually overlap with the brick
			if (ballCenterX + r < left) continue;
			if (ballCenterX - r > right) continue;
			if (ballCenterY + r < bottom) continue;
			if (ballCenterY - r > top) continue;

			bool destroyed = false;
			BlockType type;

			// resistance of purple bricks: purple -> red -> blue
			if (grid[i][j] == BlockType::PurpleBlock) {
				grid[i][j] = BlockType::RedBlock;
			}
			else if (grid[i][j] == BlockType::RedBlock) {
				grid[i][j] = BlockType::BlueBlock;
			}
			else if (grid[i][j] == BlockType::BlueBlock) {
				type = BlockType::BlueBlock;

				grid[i][j] = BlockType::Empty;
				destroyed = true;

				blockCount--;

				// shake screen when destroying a block
				shake.active = true;
				shake.duration = 0.15f;

				if (blockCount == 0) {
					gameOver = true;
				}
			}
			else if (grid[i][j] == BlockType::GreenBlock) {
				type = BlockType::GreenBlock;

				grid[i][j] = BlockType::Empty;
				destroyed = true;

				// green blocks give an extra life when destroyed
				lives++;

				blockCount--;

				shake.active = true;
				shake.duration = 0.15f;

				if (blockCount == 0) {
					gameOver = true;
				}
			}
			else if (grid[i][j] == BlockType::YellowBlock) {
				type = BlockType::YellowBlock;

				grid[i][j] = BlockType::Empty;
				destroyed = true;

				// purple blocks give extra score
				score += 4;

				blockCount--;

				shake.active = true;
				shake.duration = 0.15f;

				if (blockCount == 0) {
					gameOver = true;
				}
			}

			score++;

			// add destroyed block to animations for visual effect
			if (destroyed) {
				animations.push_back({ i, j, 1.0f, type });
			}

			// determine which side of the brick the ball collided with
			// and update its velocity and position based on that
			float overlapLeft = (ballCenterX + r) - left;
			float overlapRight = right - (ballCenterX - r);
			float overlapTop = top - (ballCenterY - r);
			float overlapBottom = (ballCenterY + r) - bottom;

			float minOverlap = std::min({ overlapLeft, overlapRight, overlapTop, overlapBottom });

			if (minOverlap == overlapLeft) {
				ballVelocity.x = -std::abs(ballVelocity.x);
				ballPos.x = left - 2 * r - 0.1f;
			}
			else if (minOverlap == overlapRight) {
				ballVelocity.x = std::abs(ballVelocity.x);
				ballPos.x = right + 0.1f;
			}
			else if (minOverlap == overlapTop) {
				ballVelocity.y = std::abs(ballVelocity.y);
				ballPos.y = top + 0.1f;
			}
			else {
				ballVelocity.y = -std::abs(ballVelocity.y);
				ballPos.y = bottom - 2 * r - 0.1f;
			}
		}
	}
}

void Game::UpdateAnimations(float deltaTimeSeconds)
{
	// iterate active animations
	for (int i = 0; i < animations.size(); i++) {
		animations[i].scale -= deltaTimeSeconds * 2.0f;

		// remove animation if it ended
		if (animations[i].scale <= 0.0f) {
			animations.erase(animations.begin() + i);
			i--;
		}
	}
}
