#pragma once
#include <vector>
#include <utility>
#include <assert.h>
#include <map>
#include <Windows.h>

#include "Square.h"
#include "Pieces/Piece.h"
#include "Position.h"
#include "Draw.h"
#include "Utils.h"

typedef std::map<Piece*, Position> PieceMap;
typedef std::pair<Piece*, Position> PieceMapElement;

/*typedef PieceMap::iterator MapElementPtr;
typedef std::vector < MapElementPtr> MapElPtrVec;*/

class Board
{
private:
	Square board[8][8];

public:
	PieceMap pieceMaps[2];
	/*MapElPtrVec movers[2];
	MapElPtrVec nonMovers[2];*/
/*  --------------------- */
private:
	void setBoard();
	void setPieceMaps();

public:
	Board();
	Board(const Board& object);
	
	~Board();

	Piece* retrievePiece(const bool& player, const char& abbreviation, int nTh = 0) const;

	void executeMove(const Draw& move);
	void executeMove(const Position& start, const Position& end);

	// POSITION GETTER HELPERS
	static bool on(const Position& position);

	bool isOpponent(const bool& player, const Piece* targetPiece) const;
	bool isOpponent(const Piece* ownPiece, const Piece* targetPiece) const;
	bool isValidDestination(const Position& dest, const int& player) const;
	int isOwnPiece(const bool& player, const Position& position) const;

	// OVERLOADS
	Piece* operator[](const Position& position) const;
	Piece*& operator[](const Position& position);

	// WIP
	void printMoveVecs() const;
	void printBlockingPieces(const int& player) const;
	void print() const;
	// void printPieceMaps() const;
};