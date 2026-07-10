#include <iostream>
#include <array>
#include <string>
#include <thread>
#include <chrono>

constexpr int GRID_SIZE = 20;
constexpr char ALIVE = '#';
constexpr char DEAD = ' ';

void clear_screen(){
    std::cout << std::string(80, '\n');
    std::cout.flush();
}


int count_neighbours(std::array<std::array<char, GRID_SIZE>, GRID_SIZE>& grid, int x, int y){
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


int print_3x3(std::array<std::array<char, GRID_SIZE>, GRID_SIZE>& grid, int x, int y){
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
    return 0;
}


void print_grid(std::array<std::array<char, GRID_SIZE>, GRID_SIZE>& grid){
    int width = grid[0].size();
    int length = grid.size();
    for (int i=0; i<length; i++){
        for (int j=0; j<width; j++)
            {std::cout << grid[i][j] << DEAD;}
            std::cout << std::endl;
        }
}


char alive_rules(int result){
    char alive{};
    if (result <= 1){
        alive = DEAD;
    }else if ((result==2)||(result==3)){
        alive = ALIVE;
    }else if (result >= 4){
        alive = DEAD;
    } return alive;
};


char dead_rules(int result){
    char alive{};
    if (result == 3){
        alive = ALIVE;
    } else {
        alive = DEAD;
    } return alive;
}


int main(){
    std::array<std::array<char, GRID_SIZE>, GRID_SIZE> grid{};
    std::array<std::array<char, GRID_SIZE>, GRID_SIZE> newgrid{};
    
    for (auto& row : grid)
    row.fill(DEAD);

    for (auto& row : newgrid)
    row.fill(DEAD);


    grid[8][11] = ALIVE;
    grid[8][10] = ALIVE;

    grid[9][10] = ALIVE;
    grid[9][9] = ALIVE;
    grid[10][10] = ALIVE;
    


    int result;
    clear_screen();
    print_grid(grid);


    for (int a=0; a<100; a++){
        for (int i=0; i<GRID_SIZE; i++){
            for (int j=0; j<GRID_SIZE; j++){
                result = count_neighbours(grid,j-1,i-1);
                
                if (grid[i][j]==DEAD){newgrid[i][j] = dead_rules(result);}
                else if (grid[i][j]= ALIVE){newgrid[i][j] = alive_rules(result);}
            }
        } 

        std::this_thread::sleep_for(std::chrono::milliseconds(1000));
        clear_screen();
        print_grid(newgrid);

        grid = newgrid;
        newgrid = std::array<std::array<char, GRID_SIZE>, GRID_SIZE>{};
        for (auto& row : newgrid)
        row.fill(DEAD);
    }


    return 0;
}