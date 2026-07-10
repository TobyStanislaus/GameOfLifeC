#include <iostream>
#include <array>
#include <string>
#include <thread>
#include <chrono>


constexpr std::size_t GRID_SIZE = 20;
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
    for (std::size_t i=y; i<y+3; i++){
        for (std::size_t j=x; j<x+3; j++){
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
    for (const auto& row: grid){
        for (const auto& cell: row){
            std::cout << cell << DEAD;}
    std::cout << '\n';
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
    for (std::size_t i=0; i<GRID_SIZE; i++){
        for (std::size_t j=0; j<GRID_SIZE; j++){
            int neighbours = count_neighbours(grid,j-1,i-1);
            newgrid[i][j] = next_state(grid[i][j], neighbours);

        }
    } 
}


void display_grid(const Grid& grid, int gens){
    clear_screen();
    std::cout << "Generation: " << gens << "\n";
    print_grid(grid);
}


void clear_grid(Grid& grid){
    for (auto& row:grid){
        row.fill(DEAD);
    }
}


int main(){
    //Initialising the grid - all DEAD at the start
    Grid grid{};
    Grid newgrid{};

    clear_grid(grid);
    clear_grid(newgrid);

    //creating initial pattern - which ones are alive
    grid[8][11] = ALIVE;
    grid[8][10] = ALIVE;

    grid[9][10] = ALIVE;
    grid[9][9] = ALIVE;
    grid[10][10] = ALIVE;
    

    display_grid(grid, 0);

    for (std::size_t gens=1; gens<GENERATIONS+1; gens++){
        progress_generation(grid, newgrid);

        std::this_thread::sleep_for(std::chrono::milliseconds(RATE_IN_MS));
        display_grid(newgrid, gens);
        std::swap(grid, newgrid);
    }
    return 0;
}