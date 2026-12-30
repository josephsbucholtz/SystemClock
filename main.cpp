#include <ctime>
#include <raylib.h>

#include <iostream>
#include <time.h>
#include <vector>

std::vector<Texture2D> load()
{
	Texture2D zero { LoadTexture("./Numbers/0.png") };
	Texture2D one { LoadTexture("./Numbers/1.png") };
	Texture2D two { LoadTexture("./Numbers/2.png") };
	Texture2D three { LoadTexture("./Numbers/3.png") };
	Texture2D four { LoadTexture("./Numbers/4.png") };
	Texture2D five { LoadTexture("./Numbers/5.png") };
	Texture2D six { LoadTexture("./Numbers/6.png") };
	Texture2D seven { LoadTexture("./Numbers/7.png") };
	Texture2D eight { LoadTexture("./Numbers/8.png") };
	Texture2D nine { LoadTexture("./Numbers/9.png") };

	return {
		zero,
		one,
		two, 
		three, 
		four, 
		five,
		six, 
		seven, 
		eight, 
		nine,
	};
}

int main()
{
	InitWindow(1600, 1000, "SystemClock");

	SetTargetFPS(60);

	std::vector<Texture2D> nums { load() };

	while (!WindowShouldClose())
	{
		BeginDrawing();

		ClearBackground(BLACK);

		time_t now = time(NULL);
    	struct tm *local = localtime(&now);

		int hour { local->tm_hour };
		int minute { local->tm_min };
		int second { local->tm_sec };

		std::cout << hour << " " << minute << " " << second << std::endl;


		EndDrawing();
	}


	CloseWindow();
	return 0;
}

