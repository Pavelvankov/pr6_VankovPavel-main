#include <iostream>
#include <conio.h>
#include <windows.h>
using namespace std;


struct Node {
    int x, y;
    Node* next;
};

class Snake {
public:
    Node* head;
    Node* tail;

    Snake(int startX, int startY) {
        head = new Node{ startX, startY, nullptr };
        tail = head;
    }

    void move(int x, int y, bool rost = false) {
        Node* newHead = new Node{ x, y, head };
        head = newHead;
        if (!rost) {
            Node* t = head;
            while (t->next && t->next != tail)
            {
                t = t->next;
            }


            delete tail;
            tail = t;
            tail->next = nullptr;
        }
    }

    bool hit() {
        Node* t = head->next;
        while (t) {
            if (t->x == head->x && t->y == head->y)
                return true;
            t = t->next;
        }
        return false;
    }
};

int main() {
    setlocale(0, "rus");
    int speed = 600;
    int wight = 20;
    int hight = 10;
    int sqore = 0;

    int foodX = 5;
    int foodY = 5;
    int naprovlen = 3;
    bool game = true;

    Snake snake(wight / 2, hight / 2);

    while (game) {
        if (_kbhit()) {
            char c = _getch();
            if (c == 'w' && naprovlen != 1) naprovlen = 0;
            if (c == 's' && naprovlen != 0) naprovlen = 1;
            if (c == 'a' && naprovlen != 3) naprovlen = 2;
            if (c == 'd' && naprovlen != 2) naprovlen = 3;
            if (c == 27) break;
        }

        int nx = snake.head->x;
        int ny = snake.head->y;
        if (naprovlen == 0) ny--;
        if (naprovlen == 1) ny++;
        if (naprovlen == 2) nx--;
        if (naprovlen == 3) nx++;

        //границы
        if (nx < 0 || nx >= wight || ny < 0 || ny >= hight) {
            game = false;
            break;
        }

        bool rost = (nx == foodX && ny == foodY);

        snake.move(nx, ny, rost);

        if (snake.hit()) {
            game = false;
            break;
        }

        if (rost) {
            bool b = false;
            while (!b) {
                b = true;
                foodX = rand() % wight;
                foodY = rand() % hight;


                Node* t = snake.head;
                while (t) {
                    if (t->x == foodX && t->y == foodY) {
                        b = false;
                        break;
                    }
                    t = t->next;
                }
            }
            sqore += 1;
            if (speed > 100)
                speed -= 50;
        }


        //отрисовка
        system("cls");
        for (int j = 0; j < hight; j++) {
            for (int i = 0; i < wight; i++) {
                bool print = false;

                if (i == foodX && j == foodY) {
                    cout << "*";
                    print = true;
                }
                else {
                    Node* t = snake.head;
                    while (t) {
                        if (t->x == i && t->y == j) {
                            cout << "O";
                            print = true;
                            break;
                        }
                        t = t->next;
                    }
                }

                if (!print) cout << ".";
            }
            cout << "\n";
        }

        for (int i = 0; i < wight; i++) {
            cout << "-";

        }
        cout << endl;
        cout << "Управлние: W — движение вверх, A — движение влево, S — движение вниз, D — движение вправо";


        Sleep(speed);
    }

    system("cls");
    cout << "Вы проиграли!" << endl;
    cout << "ваш счет: " << sqore;
    return 0;
}
