#pragma once
#include "Board.h"
#include "Window.h"
#include "Input.h"
#include "Pieces/Piece.h"
#include "MoveGetter.h"
#include "Draw.h"

class Game
{
private:
	Board board;
	Window window;
	Input* input;
	bool currentPlayer;

	void initMoveVecs();
	void switchPlayer();

	void reset(const std::string& message);

	// WIP
	void displayPieceMaps();
	void displayMoveVecs();
public:
	Game(Board& board);
	void play();
};

