/*********************************
 * Автор:   Сабитов И.И. ПИ-261  *
 * Задание: Консольная игра Змейка *
 *********************************/

#include <cstdlib>
#include <ctime>
#include <iostream>
#include <vector>

using namespace std;

struct Point {
  int row;
  int column;
};

bool isSnakeCell(vector<Point>& snakeBody, int row, int column, int startIndex) {
  int bodySize;
  int segmentIndex;

  bodySize = snakeBody.size();
  for (segmentIndex = startIndex; segmentIndex < bodySize; ++segmentIndex) {
    if (snakeBody[segmentIndex].row == row && snakeBody[segmentIndex].column == column) {
      return true;
    }
  }
  return false;
}

bool spawnApple(Point& applePosition, vector<Point>& snakeBody, int boardHeight, int boardWidth) {
  vector<Point> freeCells;
  Point cell;
  int rowIndex;
  int columnIndex;
  int freeCount;
  int randomIndex;

  for (rowIndex = 0; rowIndex < boardHeight; ++rowIndex) {
    for (columnIndex = 0; columnIndex < boardWidth; ++columnIndex) {
      if (!isSnakeCell(snakeBody, rowIndex, columnIndex, 0)) {
        cell.row = rowIndex;
        cell.column = columnIndex;
        freeCells.push_back(cell);
      }
    }
  }

  freeCount = freeCells.size();
  if (freeCount == 0) {
    return false;
  }

  randomIndex = rand() % freeCount;
  applePosition = freeCells[randomIndex];
  return true;
}

void drawBoard(vector<Point>& snakeBody, Point applePosition, int boardHeight, int boardWidth, int appleScore) {
  int totalBorderWidth;
  int borderIndex;
  int rowIndex;
  int columnIndex;

  totalBorderWidth = boardWidth + 2;
  cout << "Apples: " << appleScore << "\n";

  for (borderIndex = 0; borderIndex < totalBorderWidth; ++borderIndex) {
    cout << "#";
  }
  cout << "\n";

  for (rowIndex = 0; rowIndex < boardHeight; ++rowIndex) {
    cout << "#";
    for (columnIndex = 0; columnIndex < boardWidth; ++columnIndex) {
      if (snakeBody[0].row == rowIndex && snakeBody[0].column == columnIndex) {
        cout << "@";
      } else if (isSnakeCell(snakeBody, rowIndex, columnIndex, 1)) {
        cout << "o";
      } else if (applePosition.row == rowIndex && applePosition.column == columnIndex) {
        cout << "*";
      } else {
        cout << ".";
      }
    }
    cout << "#\n";
  }

  for (borderIndex = 0; borderIndex < totalBorderWidth; ++borderIndex) {
    cout << "#";
  }
  cout << "\n";
}

int main() {
  int minBoardSize;
  int maxBoardSize;
  int boardHeight;
  int boardWidth;
  int appleScore;
  Point applePosition;
  Point headSegment;
  Point middleSegment;
  Point tailSegment;
  vector<Point> snakeBody;

  minBoardSize = 4;
  maxBoardSize = 20;
  srand(time(0));

  cout << "Enter board height and width (from 4 to 20): ";
  if (!(cin >> boardHeight >> boardWidth) || boardHeight < minBoardSize || boardHeight > maxBoardSize || boardWidth < minBoardSize || boardWidth > maxBoardSize) {
    cout << "INVALID\n";
    return 1;
  }

  headSegment.row = boardHeight / 2;
  headSegment.column = boardWidth / 2;
  middleSegment.row = boardHeight / 2;
  middleSegment.column = boardWidth / 2 - 1;
  tailSegment.row = boardHeight / 2;
  tailSegment.column = boardWidth / 2 - 2;

  snakeBody.push_back(headSegment);
  snakeBody.push_back(middleSegment);
  snakeBody.push_back(tailSegment);

  appleScore = 0;
  if (!spawnApple(applePosition, snakeBody, boardHeight, boardWidth)) {
    cout << "VICTORY! Score: " << appleScore << "\n";
    return 0;
  }

  drawBoard(snakeBody, applePosition, boardHeight, boardWidth, appleScore);

  return 0;
}