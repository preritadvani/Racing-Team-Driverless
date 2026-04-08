#include <iostream>
#include<deque>
#include <ncurses.h>
#include <cstdlib>
#include <ctime>
using namespace std;



struct Point{
    int x; int y;
    Point operator+(const Point &other) const{
        return {x+other.x,y+other.y};
    }
    bool operator==(const Point& other) const {
        return x==other.x && y==other.y;
    }

};

enum class Direction { UP, DOWN, LEFT, RIGHT };

class Snake {
private:
    deque<Point> body;   
    Direction dir;

public:
    Snake();

    void move();
    void grow();
    bool checkSelfCollision() const {
        for (int i = 1; i < body.size(); i++) {
            if (body[i] == body[0]) return true;
        }
        return false;
    }
    void SetDirection(Direction NewDir);

    Point getHead() const {
        return body.front();
    }

    const deque<Point>& getBody() const {
        return body;
    }
};
Snake::Snake() {
    body.push_back({10, 10});
    body.push_back({9, 10});
    body.push_back({8, 10});
    dir = Direction::RIGHT;
}

class Food {
private:
    Point pos;

public:
    void spawn(int width, int height, const deque<Point>& snakeBody);
    Point getPosition() const{
        return pos;
    }
};

void Food::spawn(int width, int height, const deque<Point>& snakeBody) {
    while (true) {
        int x = rand() % width;
        int y = rand() % height;

        Point newPos = {x, y};

        bool onSnake = false;

        for (auto &p : snakeBody) {
            if (p == newPos) {
                onSnake = true;
                break;
            }
        }

        if (!onSnake) {
            pos = newPos;
            break;
        }
    }
}

void Snake::grow() {
    body.push_back(body.back());
}
void Snake::move(){
    Point head = body.front();

    if (dir == Direction::UP) head.y--;
    else if (dir == Direction::DOWN) head.y++;
    else if (dir == Direction::LEFT) head.x--;
    else if (dir == Direction::RIGHT) head.x++;

    body.push_front(head);
    body.pop_back();
}

void Snake::SetDirection(Direction NewDir){
    if (NewDir==Direction::UP && dir!=Direction::DOWN) dir=NewDir;
    if (NewDir==Direction::DOWN && dir!=Direction::UP) dir=NewDir;
    if (NewDir==Direction::LEFT && dir!=Direction::RIGHT) dir=NewDir;
    if (NewDir==Direction::RIGHT && dir!=Direction::LEFT) dir=NewDir;
}


int main() {
    initscr();
    noecho();
    curs_set(0);
    keypad(stdscr, TRUE);
    nodelay(stdscr, TRUE);

    int width = 40;
    int height = 20;

    Snake snake1;
    Food food;
    int score = 0;

    srand(time(0));
    food.spawn(width, height, snake1.getBody());

    while (true) {
        int ch = getch();

        if (ch=='w') snake1.SetDirection(Direction::UP);
        if (ch=='a') snake1.SetDirection(Direction::LEFT);
        if (ch=='s') snake1.SetDirection(Direction::DOWN);
        if (ch=='d') snake1.SetDirection(Direction::RIGHT);

        snake1.move();

        Point head = snake1.getHead();

        // Wall collision
        if (head.x <= 0 || head.x >= width-1 ||
            head.y <= 0 || head.y >= height-1)
            break;

        // Self collision
        if (snake1.checkSelfCollision())
            break;

        // Food
        if (head == food.getPosition()) {
            snake1.grow();
            score++;
            food.spawn(width, height, snake1.getBody());
        }

        clear();

        // Draw borders
        for (int i = 0; i < width; i++) {
            mvprintw(0, i, "#");
            mvprintw(height-1, i, "#");
        }
        for (int i = 0; i < height; i++) {
            mvprintw(i, 0, "#");
            mvprintw(i, width-1, "#");
        }

        // Draw snake
        for (auto &p : snake1.getBody())
            mvprintw(p.y, p.x, "O");

        // Draw food
        Point f = food.getPosition();
        mvprintw(f.y, f.x, "*");

        mvprintw(0, 2, "Score: %d", score);

        refresh();
        napms(100);
    }
    clear();
    mvprintw(height/2, width/2 - 5, "GAME OVER");
    mvprintw(height/2 + 1, width/2 - 7, "Final Score: %d", score);
    refresh();
    napms(2000);
    endwin();
}
