#include <iostream>
#include <Windows.h>
#include <conio.h>
int trace[50];
int positions[11];
int IDS = 1;
int winners_count = 0;
int winners[11];
void UpdateTrace()
{
	system("cls");
	for (int i = 0; i < 50; i++)
	{
		trace[i]=0;
	}
	for (int i = 0; i < 11; i++)
	{
		if (positions[i]<50)
			trace[positions[i]] = i + 1;
	}
	for (int i = 0; i < 50; i++)
	{
		if (trace[i] == 0) {
			std::cout <<"~ ";
		}
		else
		{
			std::cout << trace[i] << " ";
		}
	}
	
	std::cout << std::endl;
}
void startRace(int id)
{
	srand(static_cast<unsigned int>(time(NULL)) + id);

	for (int i = 0; i < 50; i += rand() % 3)
	{
		Sleep(rand() % 3001);
		positions[id - 1] = i;
		trace[i] = id;
	}
	std::cout << "\n Черепашка: #" << id << " закончила забег! \n" << std::endl;
	winners[winners_count] = id;
	winners_count++;
}
void setID()
{
	startRace(IDS++);
}
int main()
{
	setlocale(0, "rus");
	HANDLE threads[11];
	DWORD IdTHreads[11];
	for (int i = 0; i < 11; i++) {
		threads[i] = CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)setID, NULL, 0, &IdTHreads[i]);
	}
	while (winners_count != 11)
	{
		UpdateTrace();
		Sleep(100);
	}
	WaitForMultipleObjects(11, threads, TRUE, INFINITE);
	UpdateTrace();
	std::cout << "Победители: " << std::endl;
	for (int x = 0; x < winners_count; x++)
	{
		CloseHandle(threads[x]);
		std::cout << "#" << x + 1 << " место заняла черепашка #" << winners[x] << std::endl;
	}
	_getch();
}