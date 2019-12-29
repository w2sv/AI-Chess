#pragma once
#include "Board.h"
#include "Window.h"
#include "Input.h"
#include "Pieces/Piece.h"
#include "MoveGetter.h"
#include "Draw.h"

#include "Utils.h"

class Game
{
private:
	Board board;
	Window window;
	bool currentPlayer;

	void initMoveVecs();

	void reset(const std::string& message, const Board& board);

	// WIP
	void displayPieceMaps();
	void displayMoveVecs();
public:
	Game(Board& board);
	void play();
};

