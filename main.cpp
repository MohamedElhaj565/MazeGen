#include <iostream>
#include <vector>
#include <random>
#include <chrono>
#include <thread>
#include <algorithm>

#ifdef _WIN32
    #include <windows.h>
#endif

class Maze {
private:
    int width;
    int height;
    int delayMs; // delay between animation frames (smaller = faster)
    std::vector<std::vector<char>> grid;
    std::mt19937 rng;

public:
    Maze(int w, int h, int delay = 20)
        : width(w), height(h), delayMs(delay)
    {
        // seed RNG
        std::random_device rd;
        rng = std::mt19937(rd());

        // fill grid with walls '#'
        grid.assign(height, std::vector<char>(width, '#'));
    }

    void generate() {
        int startX = 1;
        int startY = 1;

        grid[startY][startX] = ' ';
        print();
        std::this_thread::sleep_for(std::chrono::milliseconds(delayMs));

        generateMaze(startX, startY);

        // optional entrance and exit
        grid[startY][0] = ' ';
        grid[height - 2][width - 1] = ' ';

        print();
    }

private:
    void generateMaze(int x, int y) {
        // directions: up, down, left, right
        std::vector<std::pair<int,int>> directions = {
            {0, -1},
            {0,  1},
            {-1, 0},
            {1,  0}
        };

        // random order for backtracking
        std::shuffle(directions.begin(), directions.end(), rng);

        for (auto [dx, dy] : directions) {
            int nextX = x + 2 * dx;
            int nextY = y + 2 * dy;

            if (isInBounds(nextX, nextY) && grid[nextY][nextX] == '#') {
                int wallX = x + dx;
                int wallY = y + dy;

                // carve wall + next cell
                grid[wallY][wallX] = ' ';
                grid[nextY][nextX] = ' ';

                // animate this carving step
                print();
                std::this_thread::sleep_for(std::chrono::milliseconds(delayMs));

                // recursive step
                generateMaze(nextX, nextY);
            }
        }
        // when no directions are valid, function returns → backtracking
    }

    bool isInBounds(int x, int y) const {
        return x > 0 && x < width - 1 && y > 0 && y < height - 1;
    }

    void clearScreen() const {
#ifdef _WIN32
        // move cursor to top-left (no full clear needed)
        HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
        COORD pos = {0, 0};
        SetConsoleCursorPosition(hOut, pos);
#else
        std::cout << "\x1B[2J\x1B[H";
#endif
    }

    void print() const {
        clearScreen();

        for (int y = 0; y < height; ++y) {
            for (int x = 0; x < width; ++x) {
                if (grid[y][x] == '#') {
                    // wall
                    std::cout << "██";
                } else {
                    // path
                    std::cout << "  ";
                }
            }
            std::cout << '\n';
        }
        std::cout.flush();
    }
};

int main() {
    // maze dimensions (odd numbers look best)
    int width  = 31;   // number of cells horizontally
    int height = 21;   // number of cells vertically

    // delay controls animation speed in ms (10–40 is good)
    Maze maze(width, height, 20);
    maze.generate();

    std::cout << "\nMaze generation complete. Press Enter to exit...";
    std::cin.get();
    return 0;
}