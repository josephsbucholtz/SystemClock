#include <ctime>
#include <raylib.h>

#include <iostream>
#include <time.h>
#include <vector>

struct Day 
{
	int hour {};
	int min {};
	int sec {};
};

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


void drawClock(const std::vector<Texture2D>& numbers, const Day& day)
{
	Texture2D hour_first {};
	Texture2D hour_second {};

	Texture2D min_first {};
	Texture2D min_second {};

	Texture2D sec_first {};
	Texture2D sec_second {};



	DrawTextureEx(hour_first, {100, 100}, 0, 0.3, WHITE);
	DrawTextureEx(hour_second, {120, 100}, 0, 0.3, WHITE);

	DrawText(":", 140, 100, 100, WHITE);

	DrawTextureEx(min_first, {150, 100}, 0, 0.3, WHITE);
	DrawTextureEx(min_second, {170, 100}, 0, 0.3, WHITE);

	DrawText(":", 180, 100, 100, WHITE);

	DrawTextureEx(sec_first, {200, 100}, 0, 0.3, WHITE);
	DrawTextureEx(sec_second, {220, 100}, 0, 0.3, WHITE);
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

		Day day {local->tm_hour, local->tm_min, local->tm_sec};

		std::cout << day.hour << " " << day.min << " " << day.sec << std::endl;

		drawClock(nums, day);

		EndDrawing();
	}


	CloseWindow();
	return 0;
}

