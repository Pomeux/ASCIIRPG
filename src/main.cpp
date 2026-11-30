#include <iostream>
#include <chrono>
#include <windows.h>
#include <conio.h>
#include <string>
#include <unistd.h>

using namespace std;

char getTouchPress()
{
    if (_kbhit())
    {
        char touch=_getch();
        return touch;
    }
    return 0;
}

void moveCursor(int length,int width,int i)
{
    //cmd:30 ligne, 120 colonne
    int line=(30-length)/2;
    int columns=(120-width)/2;
    cout << "\33[" << to_string(line+i) << ";" <<  to_string(columns)<<"H";
    //cout << "\033[1;10H";
}



void printMap(int x,int y)
{

    cout << "\033[H";



    for (int i=0;i<3;i++)
    {
        moveCursor(3,3,i);
        for (int j=0;j<3;j++)
        {

            if (i+1==x && j+1==y)
            {
                cout << "P";
            } else
            {
                cout << "_";
            }
        }
        cout <<"\n";
    }



}

int main()
{

    cout << "\033[?25l";
    //il faut afficher la grille
    //reset
    //puis affiché la mise à jour
    SetConsoleOutputCP(CP_UTF8); // Active l'affichage UTF-8 (accents et caractères ASCII spéciaux)



    bool inGame=true;
    int x=1;
    int y=1;
    while (inGame)
    {


        //char touch= getTouchPress();
        char touch=getTouchPress();

        switch (touch)
        {
            case 'z':
                if (x>1)
                    x-=1;
                break;
            case 's':
                if (x<3)
                    x+=1;
                break;
            case 'd':
                if (y<3)
                    y+=1;
                break;
            case 'q':
                if (y>1)
                    y-=1;
                break;
        }

        printMap(x,y);
        cout << endl;
        cout << "x " << x << "y " << y << endl;

    }


    return 0;

}