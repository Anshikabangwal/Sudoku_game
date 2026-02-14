#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define N 9
#define REMOVE_CELLS 40

int puzzle[N][N];
int solution[N][N];
int userGrid[N][N];

void display(int grid[N][N]);
bool fillGrid(int grid[N][N]);
bool isSafe(int grid[N][N], int row, int col, int num);
bool findEmpty(int grid[N][N], int *row, int *col);
void generatePuzzle();
void copyGrid(int src[N][N], int dest[N][N]);
int countSolutions(int grid[N][N], int *count);
void removeCells(int grid[N][N]);
void playGame();
bool isComplete();
void showRules();

int main() {

    int choice;
    srand(time(NULL));

    while (1) {

        printf("\n======= SUDOKU SYSTEM =======\n");
        printf("1. View Rules\n");
        printf("2. Play Sudoku\n");
        printf("3. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch(choice) {

            case 1:
                showRules();
                break;

            case 2:
                generatePuzzle();   // Automatically generate new puzzle
                playGame();
                break;

            case 3:
                return 0;

            default:
                printf("Invalid choice!\n");
        }
    }
}

void showRules() {
    printf("\n===== SUDOKU RULES =====\n");
    printf("1. Fill numbers from 1 to 9.\n");
    printf("2. Each number must appear only once in each row.\n");
    printf("3. Each number must appear only once in each column.\n");
    printf("4. Each number must appear only once in each 3x3 box.\n");
    printf("5. You cannot change original clues.\n");
}

void playGame() {

    int choice;
    int row, col, num;
    bool solutionShown = false;

    printf("\n=== NEW SUDOKU GENERATED ===\n");
    display(userGrid);   // Show puzzle immediately

    while (1) {

        printf("\n------ PLAY MENU ------\n");
        printf("1. Enter Move\n");
        printf("2. Show Solution (Locks Puzzle)\n");
        printf("3. Exit to Main Menu\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch(choice) {

            case 1:

                if (solutionShown) {
                    printf("Solution already viewed. Puzzle is locked!\n");
                    break;
                }

                printf("Enter row (1-9), column (1-9), number (1-9): ");
                scanf("%d %d %d", &row, &col, &num);

                row--; col--;

                if (row < 0 || row >= 9 || col < 0 || col >= 9 || num < 1 || num > 9) {
                    printf("Invalid input range!\n");
                    break;
                }

                if (puzzle[row][col] != 0) {
                    printf("Cannot change original clue!\n");
                    break;
                }

                if (solution[row][col] == num) {
                    userGrid[row][col] = num;
                    printf("Correct move!\n");
                } else {
                    printf("Wrong move!\n");
                }

                display(userGrid);   // 🔥 Updated board shown every time

                if (isComplete()) {
                    printf("\n🎉 Congratulations! You solved it!\n");
                    return;
                }

                break;

            case 2:
                printf("\n--- SOLUTION ---\n");
                display(solution);
                solutionShown = true;
                break;

            case 3:
                return;

            default:
                printf("Invalid choice!\n");
        }
    }
}


bool isComplete() {
    for(int i=0;i<N;i++)
        for(int j=0;j<N;j++)
            if(userGrid[i][j]==0)
                return false;
    return true;
}

void generatePuzzle() {

    int fullGrid[N][N] = {0};

    fillGrid(fullGrid);
    copyGrid(fullGrid, solution);
    copyGrid(fullGrid, puzzle);
    removeCells(puzzle);
    copyGrid(puzzle, userGrid);
}

bool fillGrid(int grid[N][N]) {

    int row,col;

    if(!findEmpty(grid,&row,&col))
        return true;

    int nums[9]={1,2,3,4,5,6,7,8,9};

    for(int i=0;i<9;i++){
        int r=rand()%9;
        int temp=nums[i];
        nums[i]=nums[r];
        nums[r]=temp;
    }

    for(int i=0;i<9;i++){

        if(isSafe(grid,row,col,nums[i])){

            grid[row][col]=nums[i];

            if(fillGrid(grid))
                return true;

            grid[row][col]=0;
        }
    }

    return false;
}

void removeCells(int grid[N][N]) {

    int removed=0;

    while(removed<REMOVE_CELLS){

        int row=rand()%9;
        int col=rand()%9;

        if(grid[row][col]!=0){

            int backup=grid[row][col];
            grid[row][col]=0;

            int temp[N][N];
            copyGrid(grid,temp);

            int count=0;
            countSolutions(temp,&count);

            if(count!=1)
                grid[row][col]=backup;
            else
                removed++;
        }
    }
}

int countSolutions(int grid[N][N], int *count){

    int row,col;

    if(*count>1)
        return *count;

    if(!findEmpty(grid,&row,&col)){
        (*count)++;
        return *count;
    }

    for(int num=1;num<=9;num++){

        if(isSafe(grid,row,col,num)){
            grid[row][col]=num;
            countSolutions(grid,count);
            grid[row][col]=0;
        }
    }

    return *count;
}

bool findEmpty(int grid[N][N], int *row, int *col){

    for(*row=0;*row<9;(*row)++)
        for(*col=0;*col<9;(*col)++)
            if(grid[*row][*col]==0)
                return true;

    return false;
}

bool isSafe(int grid[N][N], int row, int col, int num){

    for(int x=0;x<9;x++)
        if(grid[row][x]==num)
            return false;

    for(int x=0;x<9;x++)
        if(grid[x][col]==num)
            return false;

    int startRow=row-row%3;
    int startCol=col-col%3;

    for(int i=0;i<3;i++)
        for(int j=0;j<3;j++)
            if(grid[i+startRow][j+startCol]==num)
                return false;

    return true;
}

void display(int grid[N][N]){

    printf("\n-------------------------\n");

    for(int i=0;i<9;i++){

        for(int j=0;j<9;j++){

            if(j%3==0) printf("| ");

            if(grid[i][j]==0)
                printf(". ");
            else
                printf("%d ",grid[i][j]);
        }

        printf("|\n");

        if((i+1)%3==0)
            printf("-------------------------\n");
    }
}

void copyGrid(int src[N][N], int dest[N][N]){

    for(int i=0;i<9;i++)
        for(int j=0;j<9;j++)
            dest[i][j]=src[i][j];
}
