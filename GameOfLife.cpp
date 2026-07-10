#include <iostream>
#include <array>
#include <string>
#include <thread>
#include <chrono>

constexpr int GRID_SIZE = 20;
constexpr char ALIVE = '0';
constexpr char DEAD = ' ';
constexpr int GENERATIONS = 100;
constexpr int RATE_IN_MS = 1000;

using Grid = std::array<std::array<char, GRID_SIZE>, GRID_SIZE>;

void clear_screen(){
    std::cout << std::string(80, '\n');
    std::cout.flush();
}


int count_neighbours(const Grid& grid, int x, int y){
    int result = 0;
    for (int i=y; i<y+3; i++){
        for (int j=x; j<x+3; j++){
            if (i < 0 || j < 0 || i >= static_cast<int>(grid.size()) || j >= static_cast<int>(grid[0].size())) {
                continue;
            }
            if ((i == y + 1) && (j == x + 1)) {
                continue;
            }
            if (grid[i][j] == ALIVE){
                result+=1;
            }
        }
    }
    return result;
};

/* Debugging function
void print_3x3(const Grid& grid, int x, int y){
    for (int i=y; i<y+3; i++){
        for (int j=x; j<x+3; j++){
            if (i < 0 || j < 0 || i >= static_cast<int>(grid.size()) || j >= static_cast<int>(grid[0].size())) {
                std::cout << DEAD;
                continue;
            }
            std::cout << grid[i][j] << DEAD;
        }
        std::cout << std::endl;
    }
}
*/

void print_grid(const Grid& grid){
    int width = grid[0].size();
    int length = grid.size();
    for (int i=0; i<length; i++){
        for (int j=0; j<width; j++)
            {std::cout << grid[i][j] << DEAD;}
            std::cout << std::endl;
        }
}



char next_state(char current, int neighbours)
{
    if (current == ALIVE){
        return (neighbours == 2 || neighbours == 3)
            ? ALIVE
            : DEAD;
    }

    return neighbours == 3
        ? ALIVE
        : DEAD;
}


void progress_generation(Grid& grid, Grid& newgrid){
    for (int i=0; i<GRID_SIZE; i++){
        for (int j=0; j<GRID_SIZE; j++){
            int neighbours = count_neighbours(grid,j-1,i-1);

            newgrid[i][j] = next_state(grid[i][j], neighbours);

        }
    } 
}


void display_grid(const Grid& grid){
    clear_screen();
    print_grid(grid);
}


void copy_to_grid(Grid& grid, Grid& newgrid){
    grid = newgrid;
    newgrid = Grid{};
    for (auto& row : newgrid)
    row.fill(DEAD);
}


int main(){
    Grid grid{};
    Grid newgrid{};
    
    for (auto& row : grid)
    row.fill(DEAD);

    for (auto& row : newgrid)
    row.fill(DEAD);


    grid[8][11] = ALIVE;
    grid[8][10] = ALIVE;

    grid[9][10] = ALIVE;
    grid[9][9] = ALIVE;
    grid[10][10] = ALIVE;
    


    
    display_grid(grid);

    for (int gens=0; gens<GENERATIONS; gens++){
        progress_generation(grid, newgrid);

        std::this_thread::sleep_for(std::chrono::milliseconds(RATE_IN_MS));

        display_grid(newgrid);
        copy_to_grid(grid, newgrid);
    }
    return 0;
}