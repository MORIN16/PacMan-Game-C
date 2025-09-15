#include<stdlib.h>
#include<stdio.h>
#include<time.h>
#include<stdbool.h>
#include<windows.h>
#include <conio.h>

#define Projetil 207
#define ESC 27

#define ROW 21
#define COL 72

enum move {
  UP,
  DOWN,
  LEFT,
  RIGHT,
  STOP
}
direction;
enum ghost_move {
  UP1,
  DOWN1,
  LEFT1,
  RIGHT1,
  STOP1
}
ghost1_dir, ghost2_dir;
//enum move ghost1_dir,ghost2_dir;

void move_car(enum move dir);
void ghost1_direction();
void ghost2_direction();
void ghost1_move(enum ghost_move g1_dir);
void ghost2_move(enum ghost_move g2_dir);
//void check_for_fruit();
void rand_fruit();
void handle_fruit_eaten(int x, int y, char eater);

int car_1r, car_1c;
int ghost1_r, ghost1_c;
int ghost2_r, ghost2_c, ghost11, ghost22;
bool fruit_exists = false;
int fruit_r, fruit_c;
int points = 0; 

char grid[ROW][COL] = {
  "***********************************************************************", //0
  "*                                          &                          *", //1
  "*   ********   *********   ***************   ********************     *", //2
  "*   ********   *********   ***************   ********************     *", //3
  "*   ********   *********   ***************   ********************     *", //4
  "*   ********   *********   ***************   ********************     *", //5
  "*   ********   *********   ***************   ********************     *", //6
  "*   ********   *********   ***************   ********************     *", //7
  "*                                O                                    *", //8
  "*   ****************************   ******************************     *", //9
  "*   ****************************   ******************************     *", //10
  "*   ****************************   ******************************     *", //11
  "*   ****************************   ******************************     *", //12
  "*   ****************************   ******************************     *", //13
  "*   ****************************   ******************************     *", //14
  "*   ****************************   ******************************     *", //15
  "*   ****************************   ******************************     *", //16
  "*   ****************************   ******************************     *", //17
  "*   ****************************   ******************************     *", //18
  "*                 @                                                   *", //19
  "***********************************************************************"
}; //20

void print_grid();

int main() {
    direction = STOP;
    ghost1_dir = STOP1;
    ghost2_dir = STOP1;
    car_1r = 8; car_1c = 33;
    ghost1_r = 1; ghost1_c = 43;
    ghost2_r = 19; ghost2_c = 18;

    print_grid();
    ghost1_direction();
    ghost2_direction();
    rand_fruit();

    while (true) {
        if (_kbhit()) {
            char ch = _getch();
            switch (ch) {
                case 77: direction = RIGHT; break; // Arrow keys
                case 75: direction = LEFT; break;
                case 72: direction = UP; break;
                case 80: direction = DOWN; break;
                default: direction = STOP; break;
            }
        }

        if ((ghost1_r == car_1r && ghost1_c == car_1c) || (ghost2_r == car_1r && ghost2_c == car_1c)) {
            printf("\nGAME OVER\n");
            break;
        }

        move_car(direction);
        ghost1_move(ghost1_dir);
        ghost2_move(ghost2_dir);

        Beep(400, 70);
        system("cls");
        print_grid();
        printf("Points: %d\n", points);
    }
    return 0;
}

void print_grid() {
  int i;

  for (i = 0; i < ROW; i++)
    printf("%s\n", grid[i]);

  printf("\ng2:%d dir: %d\n", ghost22, ghost2_dir);
  printf("\ng2:%d g2:%d\n", ghost2_r, ghost2_c);
}

void rand_fruit() {
	int x, y;
	srand((unsigned) time(NULL));
	do { // Cari posisi kosong untuk menaruh buah
	  x = rand() % 20;
	  y = rand() % 70;
	} while (grid[x][y] != ' ');
	grid[x][y] = 'F';
	fruit_exists = true;
}

void handle_fruit_eaten(int x, int y, char eater) {
    if (x == fruit_r && y == fruit_c) {
        points += 10;
        fruit_exists = false;
        rand_fruit();
    }
}

void move_car(enum move dir) {
  if (dir == UP) {
    if (grid[car_1r - 1][car_1c] != '*') {
      //checking fruit
      if(grid[car_1r - 1][car_1c] == 'F'){
      	points += 10;
        fruit_exists = false;
        rand_fruit();
	  }
      grid[car_1r][car_1c] = ' ';
      grid[car_1r - 1][car_1c] = 'O';
      car_1r--;
      //printf("\nUP UP UP\n");
    }
  } else if (dir == DOWN)
  {
    if (grid[car_1r + 1][car_1c] != '*') {
      //checking fruit
      if(grid[car_1r + 1][car_1c] == 'F'){
      	points += 10;
        fruit_exists = false;
        rand_fruit();
	  }
      grid[car_1r][car_1c] = ' ';
      grid[car_1r + 1][car_1c] = 'O';
      car_1r++;
      //printf("\nDOWN\n");
    }
  }
  if (dir == LEFT) {
    if (grid[car_1r][car_1c - 1] != '*') {
      //checking fruit
      if(grid[car_1r][car_1c - 1] == 'F'){
      	points += 10;
        fruit_exists = false;
        rand_fruit();
	  }
      grid[car_1r][car_1c] = ' ';
      grid[car_1r][car_1c - 1] = 'O';
      car_1c--;
      //printf("\n LEFT\n");
    }
  } else if (dir == RIGHT)
  {
    if (grid[car_1r][car_1c + 1] != '*') {
      //checking fruit
      if(grid[car_1r][car_1c + 1] == 'F'){
      	points += 10;
        fruit_exists = false;
        rand_fruit();
	  }
      grid[car_1r][car_1c] = ' ';
      grid[car_1r][car_1c + 1] = 'O';
      car_1c++;
    }
  }
}
void ghost1_direction() {
  int ghost1;
  srand((unsigned) time(NULL));

  ghost1 = (rand() % 4) + 1;

  if (ghost1 == 1)
    ghost1_dir = UP1;
  else if (ghost1 == 2)
    ghost1_dir = DOWN1;
  if (ghost1 == 3)
    ghost1_dir = LEFT1;
  else
    ghost1_dir = RIGHT1;
}

void ghost2_direction() {
  int ghost2;
  srand((unsigned) time(NULL));
  ghost2 = (rand() % 4) + 1;

  if (ghost2 == 1)
    ghost2_dir = UP1;
  else if (ghost2 == 2)
    ghost2_dir = DOWN1;
  if (ghost2 == 3)
    ghost2_dir = LEFT1;
  else
    ghost2_dir = RIGHT1;
  // ghost22 = ghost2;
}

void ghost1_move(enum ghost_move g1_dir) {
  // Beep(200,200);
  int x, y;
  if (g1_dir == UP1) {
    if (grid[ghost1_r - 1][ghost1_c] != '*') {
      if (grid[ghost1_r - 1][ghost1_c] == 'F'){
         grid[ghost1_r][ghost1_c] = ' ';
         grid[ghost1_r - 2][ghost1_c] = '&';
         ghost1_r -= 2;
      } else{
         grid[ghost1_r][ghost1_c] = ' ';
         grid[ghost1_r - 1][ghost1_c] = '&';
         ghost1_r--;
      }

      if (grid[ghost1_r][ghost1_c] == grid[1][12] || grid[ghost1_r][ghost1_c] == grid[1][24] || grid[ghost1_r][ghost1_c] == grid[1][43]) {
        x = rand() % 2;
        switch (x) {
        case 0:
          ghost1_dir = LEFT1;
          break;
        case 1:
          ghost1_dir = RIGHT1;
          break;
        }
      } else if (grid[ghost1_r][ghost1_c] == grid[8][3]) {
        x = rand() % 2;
        switch (x) {
        case 0:
          break;
        case 1:
          ghost1_dir = RIGHT1;
          break;
        }
      } else if (grid[ghost1_r][ghost1_c] == grid[1][3]) {
        x = rand() % 2;
        switch (x) {
        case 0:
          ghost1_dir = RIGHT1;
          break;
        case 1:
          ghost1_dir = DOWN1;
          break;
        }
      } else if (grid[ghost1_r][ghost1_c] == grid[8][68]) {
        x = rand() % 2;
        switch (x) {
        case 0:
          break;
        case 1:
          ghost1_dir = LEFT1;
          break;
        }
      } else if (grid[ghost1_r][ghost1_c] == grid[1][68]) {
        x = rand() % 2;
        switch (x) {
        case 0:
          ghost1_dir = LEFT1;
          break;
        case 1:
          ghost1_dir = DOWN1;
          break;
        }
      } else if (grid[ghost1_r][ghost1_c] == grid[8][33]) {
        x = rand() % 2;
        switch (x) {
        case 0:
          ghost1_dir = LEFT1;
          break;
        case 1:
          ghost1_dir = RIGHT1;
          break;
        }
      }
    }
  } else if (g1_dir == DOWN1) {
    if (grid[ghost1_r + 1][ghost1_c] != '*') {
      if (grid[ghost1_r + 1][ghost1_c] == 'F'){
         grid[ghost1_r][ghost1_c] = ' ';
         grid[ghost1_r + 2][ghost1_c] = '&';
         ghost1_r += 2;
      } else{
         grid[ghost1_r][ghost1_c] = ' ';
         grid[ghost1_r + 1][ghost1_c] = '&';
         ghost1_r++;
      }

      if (grid[ghost1_r][ghost1_c] == grid[8][12] || grid[ghost1_r][ghost1_c] ==
        grid[8][24] || grid[ghost1_r][ghost1_c] == grid[8][43] || grid[ghost1_r][ghost1_c] == grid[19][33]) {
        x = rand() % 2;
        switch (x) {
        case 0:
          ghost1_dir = LEFT1;
          break;
        case 1:
          ghost1_dir = RIGHT1;
          break;
        }
      } else if (grid[ghost1_r][ghost1_c] == grid[8][3]) {
        x = rand() % 2;
        switch (x) {
        case 0:
          break;
        case 1:
          ghost1_dir = RIGHT1;
          break;
        }
      } else if (grid[ghost1_r][ghost1_c] == grid[19][3]) {
        x = rand() % 2;
        switch (x) {
        case 0:
          ghost1_dir = RIGHT1;
          break;
        case 1:
          ghost1_dir = UP1;
          break;
        }
      } else if (grid[ghost1_r][ghost1_c] == grid[8][68]) {
        x = rand() % 2;
        switch (x) {
        case 0:
          break;
        case 1:
          ghost1_dir = LEFT1;
          break;
        }
      } else if (grid[ghost1_r][ghost1_c] == grid[19][68]) {
        x = rand() % 2;
        switch (x) {
        case 0:
          ghost1_dir = LEFT1;
          break;
        case 1:
          ghost1_dir = UP1;
          break;
        }
      }
    }
  }
  if (g1_dir == LEFT1) {
    if (grid[ghost1_r][ghost1_c - 1] != '*') {  
      if (grid[ghost1_r][ghost1_c - 1] == 'F'){
         grid[ghost1_r][ghost1_c] = ' ';
         grid[ghost1_r][ghost1_c - 2] = '&';
         ghost1_c -= 2;
      } else{
         grid[ghost1_r][ghost1_c] = ' ';
         grid[ghost1_r][ghost1_c - 1] = '&';
         ghost1_c--;
      }
      if (grid[ghost1_r][ghost1_c] == grid[1][12] || grid[ghost1_r][ghost1_c] == grid[1][24] || grid[ghost1_r][ghost1_c] == grid[1][43]) {
        x = rand() % 2;
        switch (x) {
        case 0:
          break;
        case 1: {
          ghost1_dir = DOWN1;
          break;
        }
        }
      } else if (grid[ghost1_r][ghost1_c] == grid[8][12] || grid[ghost1_r][ghost1_c] == grid[8][24] || grid[ghost1_r][ghost1_c] == grid[8][43]) {
        x = rand() % 2;
        switch (x) {
        case 0:
          break;
        case 1: {
          ghost1_dir = UP1;
          break;
        }
        }
      } else if (grid[ghost1_r][ghost1_c] == grid[8][33]) {
        x = rand() % 2;
        switch (x) {
        case 0:
          break;
        case 1: {
          ghost1_dir = DOWN1;
          break;
        }
        }
      } else if (grid[ghost1_r][ghost1_c] == grid[1][3]) {
        x = rand() % 2;
        switch (x) {
        case 0: {
          ghost1_dir = RIGHT1;
          break;
        }

        case 1: {
          ghost1_dir = DOWN1;
          break;
        }
        }
      } else if (grid[ghost1_r][ghost1_c] == grid[8][3]) {
        x = rand() % 2;
        switch (x) {
        case 0: {
          ghost1_dir = UP1;
          break;
        }

        case 1: {
          ghost1_dir = DOWN1;
          break;
        }
        }
      } else if (grid[ghost1_r][ghost1_c] == grid[19][3]) {
        x = rand() % 2;
        switch (x) {
        case 0: {
          ghost1_dir = UP1;
          break;
        }

        case 1: {
          ghost1_dir = RIGHT1;
          break;
        }
        }
      }
    }
  } else if (g1_dir == RIGHT1) {
    if (grid[ghost1_r][ghost1_c + 1] != '*') {
      if (grid[ghost1_r][ghost1_c + 1] == 'F'){
         grid[ghost1_r][ghost1_c] = ' ';
         grid[ghost1_r][ghost1_c + 2] = '&';
         ghost1_c += 2;
      } else{
         grid[ghost1_r][ghost1_c] = ' ';
         grid[ghost1_r][ghost1_c + 1] = '&';
         ghost1_c++;
      }

      if (grid[ghost1_r][ghost1_c] == grid[1][12] || grid[ghost1_r][ghost1_c] == grid[1][24] || grid[ghost1_r][ghost1_c] == grid[1][43]) {
        x = rand() % 2;
        switch (x) {
        case 0:
          break;
        case 1: {
          ghost1_dir = DOWN1;
          break;
        }
        }
      } else if (grid[ghost1_r][ghost1_c] == grid[8][12] || grid[ghost1_r][ghost1_c] == grid[8][24] || grid[ghost1_r][ghost1_c] == grid[8][43]) {
        x = rand() % 2;
        switch (x) {
        case 0:
          break;
        case 1: {
          ghost1_dir = UP1;
          break;
        }
        }
      } else if (grid[ghost1_r][ghost1_c] == grid[8][33]) {
        x = rand() % 2;
        switch (x) {
        case 0:
          break;
        case 1: {
          ghost1_dir = DOWN1;
          break;
        }
        }
      } else if (grid[ghost1_r][ghost1_c] == grid[1][68]) {
        x = rand() % 2;
        switch (x) {
        case 0: {
          ghost1_dir = LEFT1;
          break;
        }
        case 1: {
          ghost1_dir = DOWN;
          break;
        }
        }
      } else if (grid[ghost1_r][ghost1_c] == grid[8][68]) {
        x = rand() % 2;
        switch (x) {
        case 0: {
          ghost1_dir = UP1;
          break;
        }
        case 1: {
          ghost1_dir = DOWN1;
          break;
        }
        }
      } else if (grid[ghost1_r][ghost1_c] == grid[19][68]) {
        x = rand() % 2;
        switch (x) {
        case 0: {
          ghost1_dir = UP1;
          break;
        }
        case 1: {
          ghost1_dir = LEFT1;
          break;
        }
        }
      }
    }
  }
}

void ghost2_move(enum ghost_move g2_dir) {
  // Beep(200,200);
  int x, y;
  if (g2_dir == UP1) {
    if (grid[ghost2_r - 1][ghost2_c] != '*') {
      if (grid[ghost2_r - 1][ghost2_c] == 'F'){
         grid[ghost2_r][ghost2_c] = ' ';
         grid[ghost2_r - 2][ghost2_c] = '@';
         ghost2_r -= 2;
      } else{
         grid[ghost2_r][ghost2_c] = ' ';
         grid[ghost2_r - 1][ghost2_c] = '@';
         ghost2_r--;
      }

      if (grid[ghost2_r][ghost2_c] == grid[1][12] || grid[ghost2_r][ghost2_c] == grid[1][24] || grid[ghost2_r][ghost2_c] == grid[1][43]) {
        x = rand() % 2;
        switch (x) {
        case 0:
          ghost2_dir = LEFT1;
          break;
        case 1:
          ghost2_dir = RIGHT1;
          break;
        }
      } else if (grid[ghost2_r][ghost2_c] == grid[8][3]) {
        x = rand() % 2;
        switch (x) {
        case 0:
          break;
        case 1:
          ghost2_dir = RIGHT1;
          break;
        }
      } else if (grid[ghost2_r][ghost2_c] == grid[1][3]) {
        x = rand() % 2;
        switch (x) {
        case 0:
          ghost2_dir = RIGHT1;
          break;
        case 1:
          ghost2_dir = DOWN1;
          break;
        }
      } else if (grid[ghost2_r][ghost2_c] == grid[8][68]) {
        x = rand() % 2;
        switch (x) {
        case 0:
          break;
        case 1:
          ghost2_dir = LEFT1;
          break;
        }
      } else if (grid[ghost2_r][ghost2_c] == grid[1][68]) {
        x = rand() % 2;
        switch (x) {
        case 0:
          ghost2_dir = LEFT1;
          break;
        case 1:
          ghost2_dir = DOWN1;
          break;
        }
      } else if (grid[ghost2_r][ghost2_c] == grid[8][33]) {
        x = rand() % 2;
        switch (x) {
        case 0:
          ghost2_dir = LEFT1;
          break;
        case 1:
          ghost2_dir = RIGHT1;
          break;
        }
      }
    }
  } else if (g2_dir == DOWN1) {
    if (grid[ghost2_r + 1][ghost2_c] != '*') {
      if (grid[ghost2_r + 1][ghost2_c] == 'F'){
         grid[ghost2_r][ghost2_c] = ' ';
         grid[ghost2_r + 2][ghost2_c] = '@';
         ghost2_r += 2;
      } else{
         grid[ghost2_r][ghost2_c] = ' ';
         grid[ghost2_r + 1][ghost2_c] = '@';
         ghost2_r++;
      }

      if (grid[ghost2_r][ghost2_c] == grid[8][12] || grid[ghost2_r][ghost2_c] == grid[8][24] || grid[ghost2_r][ghost2_c] == grid[8][43] || grid[ghost2_r][ghost2_c] == grid[19][33]) {
        x = rand() % 2;
        switch (x) {
        case 0:
          ghost2_dir = LEFT1;
          break;
        case 1:
          ghost2_dir = RIGHT1;
          break;
        }
      } else if (grid[ghost2_r][ghost2_c] == grid[8][3]) {
        x = rand() % 2;
        switch (x) {
        case 0:
          break;
        case 1:
          ghost2_dir = RIGHT1;
          break;
        }
      } else if (grid[ghost2_r][ghost2_c] == grid[19][3]) {
        x = rand() % 2;
        switch (x) {
        case 0:
          ghost2_dir = RIGHT1;
          break;
        case 1:
          ghost2_dir = UP1;
          break;
        }
      } else if (grid[ghost2_r][ghost2_c] == grid[8][68]) {
        x = rand() % 2;
        switch (x) {
        case 0:
          break;
        case 1:
          ghost2_dir = LEFT1;
          break;
        }
      } else if (grid[ghost2_r][ghost2_c] == grid[19][68]) {
        x = rand() % 2;
        switch (x) {
        case 0:
          ghost2_dir = LEFT1;
          break;
        case 1:
          ghost2_dir = UP1;
          break;
        }
      }
    }
  }
  if (g2_dir == LEFT1) {
    if (grid[ghost2_r][ghost2_c - 1] != '*') {
      if (grid[ghost2_r][ghost2_c - 1] == 'F'){
         grid[ghost2_r][ghost2_c] = ' ';
         grid[ghost2_r][ghost2_c - 2] = '@';
         ghost2_c -= 2;
      } else{
         grid[ghost2_r][ghost2_c] = ' ';
         grid[ghost2_r][ghost2_c - 1] = '@';
         ghost2_c--;
      }
  
      if (grid[ghost2_r][ghost2_c] == grid[1][12] || grid[ghost2_r][ghost2_c] == grid[1][24] || grid[ghost2_r][ghost2_c] == grid[1][43]) {
        x = rand() % 2;
        switch (x) {
        case 0:
          break;
        case 1: {
          ghost2_dir = DOWN1;
          break;
        }
        }
      } else if (grid[ghost2_r][ghost2_c] == grid[8][12] || grid[ghost2_r][ghost2_c] == grid[8][24] || grid[ghost2_r][ghost2_c] == grid[8][43]) {
        x = rand() % 2;
        switch (x) {
        case 0:
          break;
        case 1: {
          ghost2_dir = UP1;
          break;
        }
        }
      } else if (grid[ghost2_r][ghost2_c] == grid[8][33]) {
        x = rand() % 2;
        switch (x) {
        case 0:
          break;
        case 1: {
          ghost2_dir = DOWN1;
          break;
        }
        }
      } else if (grid[ghost2_r][ghost2_c] == grid[1][3]) {
        x = rand() % 2;
        switch (x) {
        case 0: {
          ghost2_dir = RIGHT1;
          break;
        }

        case 1: {
          ghost2_dir = DOWN1;
          break;
        }
        }
      } else if (grid[ghost2_r][ghost2_c] == grid[8][3]) {
        x = rand() % 2;
        switch (x) {
        case 0: {
          ghost2_dir = UP1;
          break;
        }

        case 1: {
          ghost2_dir = DOWN1;
          break;
        }
        }
      } else if (grid[ghost2_r][ghost2_c] == grid[19][3]) {
        x = rand() % 2;
        switch (x) {
        case 0: {
          ghost2_dir = UP1;
          break;
        }

        case 1: {
          ghost2_dir = RIGHT1;
          break;
        }
        }
      }
    }
  } else if (g2_dir == RIGHT1) {
    if (grid[ghost2_r][ghost2_c + 1] != '*') {
      if (grid[ghost2_r][ghost2_c + 1] == 'F'){
         grid[ghost2_r][ghost2_c] = ' ';
         grid[ghost2_r][ghost2_c + 2] = '@';
         ghost2_c += 2;
      } else{
         grid[ghost2_r][ghost2_c] = ' ';
         grid[ghost2_r][ghost2_c + 1] = '@';
         ghost2_c++;
      }

      if (grid[ghost2_r][ghost2_c] == grid[1][12] || grid[ghost2_r][ghost2_c] == grid[1][24] || grid[ghost2_r][ghost2_c] == grid[1][43]) {
        x = rand() % 2;
        switch (x) {
        case 0:
          break;
        case 1: {
          ghost2_dir = DOWN1;
          break;
        }
        }
      } else if (grid[ghost2_r][ghost2_c] == grid[8][12] || grid[ghost2_r][ghost2_c] == grid[8][24] || grid[ghost2_r][ghost2_c] == grid[8][43]) {
        x = rand() % 2;
        switch (x) {
        case 0:
          break;
        case 1: {
          ghost2_dir = UP1;
          break;
        }
        }
      } else if (grid[ghost2_r][ghost2_c] == grid[8][33]) {
        x = rand() % 2;
        switch (x) {
        case 0:
          break;
        case 1: {
          ghost2_dir = DOWN1;
          break;
        }
        }
      } else if (grid[ghost2_r][ghost2_c] == grid[1][68]) {
        x = rand() % 2;
        switch (x) {
        case 0: {
          ghost2_dir = LEFT1;
          break;
        }
        case 1: {
          ghost2_dir = DOWN1;
          break;
        }
        }
      } else if (grid[ghost2_r][ghost2_c] == grid[8][68]) {
        x = rand() % 2;
        switch (x) {
        case 0: {
          ghost2_dir = UP1;
          break;
        }
        case 1: {
          ghost2_dir = DOWN1;
          break;
        }
        }
      } else if (grid[ghost2_r][ghost2_c] == grid[19][68]) {
        x = rand() % 2;
        switch (x) {
        case 0: {
          ghost2_dir = UP1;
          break;
        }
        case 1: {
          ghost2_dir = LEFT1;
          break;
        }
        }
      }
    }
  }
}


