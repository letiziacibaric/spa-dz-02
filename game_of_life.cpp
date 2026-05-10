#include "game_of_life.h"
#include <cstdlib>
#include <ctime>

game_of_life::game_of_life()
{
    srand(time(0));

    for (int i = 0; i < REDAKA; i++)
    {
        for (int j = 0; j < STUPACA; j++)
        {
            _generacija[i][j] = slucajna_vrijednost();
        }
    }
}

bool game_of_life::slucajna_vrijednost()
{
    return rand() % 4 == 0;
}

bool game_of_life::celija_zauzeta(int i, int j)
{
    if (i < 0 || i >= REDAKA || j < 0 || j >= STUPACA)
    {
        return false;
    }

    return _generacija[i][j];
}

void game_of_life::iscrtaj()
{
    system("cls");

    for (int i = 0; i < REDAKA; i++)
    {
        for (int j = 0; j < STUPACA; j++)
        {
            if (_generacija[i][j])
            {
                cout << "*";
            }
            else
            {
                cout << "-";
            }
        }

        cout << endl;
    }
}

void game_of_life::sljedeca_generacija()
{
    for (int i = 0; i < REDAKA; i++)
    {
        for (int j = 0; j < STUPACA; j++)
        {
            int broj_susjeda = 0;

            for (int x = -1; x <= 1; x++)
            {
                for (int y = -1; y <= 1; y++)
                {
                    if (x == 0 && y == 0)
                    {
                        continue;
                    }

                    if (celija_zauzeta(i + x, j + y))
                    {
                        broj_susjeda++;
                    }
                }
            }

            if (_generacija[i][j])
            {
                if (broj_susjeda == 2 || broj_susjeda == 3)
                {
                    _sljedeca_generacija[i][j] = true;
                }
                else
                {
                    _sljedeca_generacija[i][j] = false;
                }
            }
            else
            {
                if (broj_susjeda == 3)
                {
                    _sljedeca_generacija[i][j] = true;
                }
                else
                {
                    _sljedeca_generacija[i][j] = false;
                }
            }
        }
    }

    for (int i = 0; i < REDAKA; i++)
    {
        for (int j = 0; j < STUPACA; j++)
        {
            _generacija[i][j] = _sljedeca_generacija[i][j];
        }
    }
}