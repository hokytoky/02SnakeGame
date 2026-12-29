/*********************************
 * Автор:   Сабитов И.И. ПИ-261  *
 * Задание: Консольная игра Змейка *
 *********************************/

#include <cstdlib>
#include <ctime>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

struct Point {
  int row;
  int column;
};

bool isSamePoint(Point firstPoint, Point secondPoint) {
  return firstPoint.row == secondPoint.row && firstPoint.column == secondPoint.column;
}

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

char updateDirection(char currentDirection, string commandInput) {
  char requestedDirection;

  if (commandInput.empty()) {
    return currentDirection;
  }

  requestedDirection = commandInput[0];
  if (requestedDirection >= 'a' && requestedDirection <= 'z') {
    requestedDirection = requestedDirection - 'a' + 'A';
  }

  if (requestedDirection == 'W' && currentDirection != 'S') {
    return 'W';
  }
  if (requestedDirection == 'S' && currentDirection != 'W') {
    return 'S';
  }
  if (requestedDirection == 'A' && currentDirection != 'D') {
    return 'A';
  }
  if (requestedDirection == 'D' && currentDirection != 'A') {
    return 'D';
  }
  return currentDirection;
}

Point calculateNextHead(Point currentHead, char direction) {
  Point nextHead;

  nextHead = currentHead;
  if (direction == 'W') {
    --nextHead.row;
  } else if (direction == 'S') {
    ++nextHead.row;
  } else if (direction == 'A') {
    --nextHead.column;
  } else if (direction == 'D') {
    ++nextHead.column;
  }
  return nextHead;
}

int main() {
  int minBoardSize;
  int maxBoardSize;
  int bufferClearLimit;
  int boardHeight;
  int boardWidth;
  int appleScore;
  int bodyLimit;
  int segmentIndex;
  char currentDirection;
  bool isGameOver;
  bool isVictory;
  bool willEatApple;
  string commandInput;
  Point applePosition;
  Point headSegment;
  Point middleSegment;
  Point tailSegment;
  Point nextHead;
  Point oldTail;
  vector<Point> snakeBody;

  minBoardSize = 4;
  maxBoardSize = 20;
  bufferClearLimit = 10000;
  srand(time(0));

  cout << "Enter board height and width (from 4 to 20): ";
  if (!(cin >> boardHeight >> boardWidth) || boardHeight < minBoardSize || boardHeight > maxBoardSize || boardWidth < minBoardSize || boardWidth > maxBoardSize) {
    cout << "INVALID\n";
    return 1;
  }
  cin.ignore(bufferClearLimit, '\n');

  headSegment.row = boardHeight / 2;
  headSegment.column = boardWidth / 2;
  middleSegment.row = boardHeight / 2;
  middleSegment.column = boardWidth / 2 - 1;
  tailSegment.row = boardHeight / 2;
  tailSegment.column = boardWidth / 2 - 2;

  snakeBody.push_back(headSegment);
  snakeBody.push_back(middleSegment);
  snakeBody.push_back(tailSegment);

  currentDirection = 'D';
  appleScore = 0;
  isGameOver = false;
  isVictory = false;

  if (!spawnApple(applePosition, snakeBody, boardHeight, boardWidth)) {
    isVictory = true;
    isGameOver = true;
  }

  while (!isGameOver) {
    drawBoard(snakeBody, applePosition, boardHeight, boardWidth, appleScore);
    cout << "Move (W/A/S/D, Enter to keep direction, Q to quit): ";
    getline(cin, commandInput);

    if (!commandInput.empty() && (commandInput[0] == 'Q' || commandInput[0] == 'q')) {
      cout << "Game stopped.\n";
      return 0;
    }

    currentDirection = updateDirection(currentDirection, commandInput);
    nextHead = calculateNextHead(snakeBody[0], currentDirection);

    if (nextHead.row < 0 || nextHead.row >= boardHeight || nextHead.column < 0 || nextHead.column >= boardWidth) {
      isGameOver = true;
      break;
    }

    willEatApple = isSamePoint(nextHead, applePosition);
    bodyLimit = snakeBody.size();
    if (!willEatApple) {
      --bodyLimit;
    }

    for (segmentIndex = 0; segmentIndex < bodyLimit; ++segmentIndex) {
      if (isSamePoint(nextHead, snakeBody[segmentIndex])) {
        isGameOver = true;
        break;
      }
    }
    if (isGameOver) {
      break;
    }

    oldTail = snakeBody[snakeBody.size() - 1];
    for (segmentIndex = snakeBody.size() - 1; segmentIndex > 0; --segmentIndex) {
      snakeBody[segmentIndex] = snakeBody[segmentIndex - 1];
    }
    snakeBody[0] = nextHead;

    if (willEatApple) {
      snakeBody.push_back(oldTail);
      ++appleScore;
      if (!spawnApple(applePosition, snakeBody, boardHeight, boardWidth)) {
        isVictory = true;
        isGameOver = true;
      }
    }
  }

  drawBoard(snakeBody, applePosition, boardHeight, boardWidth, appleScore);
  if (isVictory) {
    cout << "VICTORY! Score: " << appleScore << "\n";
  } else {
    cout << "GAME OVER! Score: " << appleScore << "\n";
  }

  return 0;
}