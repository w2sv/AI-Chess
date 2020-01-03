#pragma once
#include <math.h>
#include <Windows.h> // !

#include "Board.h"
#include "Window.h"
#include "Input.h"
#include "Pieces/Piece.h"
#include "MoveGetter.h"
#include "Draw.h"
#include "Check.h"
#include "Utils.h"

class Game
{
private:
	Board board;
	Window window;
	bool currentPlayer;
	bool checkBool;

	Piece* kings[2];

	void retrieveKing(const int& player);
	void rookMovementCastling(const Draw& move);
	void initMoveVecs();

	void reset(const std::string& message, const Board& board);

	void pawnPromotion(const Position& position);

	// WIP
	void displayPieceMaps();
	void displayMoveVecs();
public:
	Game(Board& board, const Window& window);
	void play();
};