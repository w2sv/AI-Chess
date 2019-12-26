#pragma once
#include <vector>
#include <iostream>
#include <stdlib.h>
#include <windows.h>
#include <utility>
#include <assert.h>

#include "Square.h"
#include "Pieces/Piece.h"
#include "Position.h"

class Board
{
private:
	Square board[8][8];
	HANDLE hConsole;
	std::vector<Piece*> pieces;

public:
	Board();
	void setBoard();
	void movePiece(Position oldPos, Position newPos);

	// OVERLOADS
	Board& operator=(const Board& object);

	Piece* operator[](const Position& position) const;
	Piece*& operator[](const Position& position);

	bool operator==(const Board& object) const;

	// POSITION GETTER HELPERS
	bool on(const int& i, const int& j) const;
	bool on(const Position& position) const;

	bool isOpponent(const int& player, const Piece* targetPiece) const;
	bool isOpponent(const Piece* piece, const Piece* targetPiece) const;
	bool isValidDestination(const Position& dest, const int& player) const;

	// DISPLAY
	void displayEdge() const;
	void display() const;
	void print() const;
};