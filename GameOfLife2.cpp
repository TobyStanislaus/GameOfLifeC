#include <iostream>
#include <array>
#include <string>
#include <thread>
#include <chrono>

void clear_screen(){
    std::cout << std::string(80, '\n');
    std::cout.flush();
}


int sum_squares(std::array<std::array<int, 20>, 20>& grid, int x, int y){
    int result = 0;
    for (int i=y; i<y+3; i++){
        for (int j=x; j<x+3; j++){
            if (i < 0 || j < 0 || i >= static_cast<int>(grid.size()) || j >= static_cast<int>(grid[0].size())) {
                continue;
            }
            if ((i == y + 1) && (j == x + 1)) {
                continue;
            }
            result += grid[i][j];
        }
    }
    return result;
};


int print_3x3(std::array<std::array<int, 20>, 20>& grid, int x, int y){
    for (int i=y; i<y+3; i++){
        for (int j=x; j<x+3; j++){
            if (i < 0 || j < 0 || i >= static_cast<int>(grid.size()) || j >= static_cast<int>(grid[0].size())) {
                std::cout << "  ";
                continue;
            }
            std::cout << grid[i][j] << " ";
        }
        std::cout << std::endl;
    }
    return 0;
}


void print_grid(std::array<std::array<int, 20>, 20>& grid){
    int width = grid[0].size();
    int length = grid.size();
    for (int i=0; i<length; i++){
        for (int j=0; j<width; j++)
            {std::cout << grid[i][j] << " ";}
            std::cout << std::endl;
        }
}


int alive_rules(int result){
    int alive{};
    if (result <= 1){
        alive = 0;
    }else if ((result==2)||(result==3)){
        alive = 1;
    }else if (result >= 4){
        alive = 0;
    } return alive;
};


int dead_rules(int result){
    int alive{};
    if (result == 3){
        alive = 1;
    } else {
        alive = 0;
    } return alive;
}


int main(){
    std::array<std::array<int, 20>, 20> grid{};
    std::array<std::array<int, 20>, 20> newgrid{};
    
    
    grid[8][11]=1;
    grid[8][10]=1;

    grid[9][10]=1;
    grid[9][9]=1;
    grid[10][10]=1;
    


    int result;
    clear_screen();
    print_grid(grid);


    for (int a=0; a<100; a++){
        for (int i=0; i<20; i++){
            for (int j=0; j<20; j++){
                result = sum_squares(grid,j-1,i-1);
                
                if (grid[i][j]==0){newgrid[i][j] = dead_rules(result);}
                else if (grid[i][j]==1){newgrid[i][j] = alive_rules(result);}
            }
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(300));
        clear_screen();

        print_grid(newgrid);

        grid = newgrid;
        newgrid = std::array<std::array<int, 20>, 20>{};
    }


    return 0;
}