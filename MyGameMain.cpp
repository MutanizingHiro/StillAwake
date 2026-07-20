#include "MyGameMain.h"
//ゲーム情報

//drink sprite
DG::Image::SP image[6];

//sprite animation

//level layout
DG::Image::SP img6;
DG::Image::SP img7;
DG::Image::SP img8;
DG::Image::SP img9;

//character
DG::Image::SP img10;

//cursor
DG::Image::SP img11;

//gameover
DG::Image::SP img12;

//status filter
DG::Image::SP img13;
DG::Image::SP img14;
DG::Image::SP img15;
DG::Image::SP img16;

XI::Mouse::SP mouse;
DG::Font::SP fontA;

int posX, posY;

int movementY;
int poshandY;

int energy;
int energyTick;
int rampUp;
int timer;
int spawntimer;
int score;

enum class State { Normal, Non };
//structure
struct Target {
	State state;
	int x;
	int y;
	ML::Box2D hitBase;
	int energy;
	int moveY;
	int score;
	int imgIndex;
	int animation_frame;
	int frameCount;
};

//drink amount
const int max_drink = 20;
Target gameobject[max_drink];

//background
ML::Box2D background[3];

//status
ML::Box2D filter[4];
//gameover
bool gameover = false;

//-----------------------------------------------------------------------------
//初期化処理
//機能概要：プログラム起動時に１回実行される（素材などの準備を行う）
//-----------------------------------------------------------------------------
void  MyGameMain_Initialize()
{
	srand((unsigned int)time(NULL));

	//targets
	image[0] = DG::Image::Create("./data/sprites/energy_drink1.png");
	image[1] = DG::Image::Create("./data/sprites/energy_drink2.png");
	image[2] = DG::Image::Create("./data/sprites/energy_drink3.png");
	image[3] = DG::Image::Create("./data/sprites/sleepy1.png");
	image[4] = DG::Image::Create("./data/sprites/sleepy2.png");
	image[5] = DG::Image::Create("./data/sprites/sleepy3.png");

	//level layout
	img6 = DG::Image::Create("./data/sprites/TvScreenFilter.png");
	img7 = DG::Image::Create("./data/sprites/hands.png");
	img8 = DG::Image::Create("./data/sprites/desk.png");
	img9 = DG::Image::Create("./data/sprites/background.png");


	//character
	img10 = DG::Image::Create("./data/sprites/misaki.png");

	//cursor
	img11 = DG::Image::Create("./data/sprites/cursor.png");

	//gameover
	img12 = DG::Image::Create("./data/sprites/gameover.png");

	//status filter
	img13 = DG::Image::Create("./data/sprites/sleepy_background.png");
	img14 = DG::Image::Create("./data/sprites/hyper_background.png");
	img15 = DG::Image::Create("./data/sprites/deepSleepy_background.png");
	img16 = DG::Image::Create("./data/sprites/highHyper_background.png");

	mouse = XI::Mouse::Create(2, 2);
	fontA = DG::Font::Create("HGS教科書体", 12, 24);

	energy = 500;
	energyTick = 0;
	rampUp = 1;

	score = 0;
	timer = 0;
	spawntimer = 1;

	//room background
	background[0] = ML::Box2D(0, 0, 480, 270);

	//desk( y axis: 270 - 100 )
	background[1] = ML::Box2D(0, 170, 480, 100);

	//tv screen filter
	background[2] = ML::Box2D(0, 0, 480, 270);

	//hands
	movementY = 1;
	poshandY = 1.0f;

	//status filter
	filter[0] = ML::Box2D(0, 0, 480, 270);//sleepy
	filter[1] = ML::Box2D(0, 0, 480, 270);//hyper
	filter[2] = ML::Box2D(0, 0, 480, 270);//deepSleep
	filter[3] = ML::Box2D(0, 0, 480, 270);//highHyper

	//drinks
	for (int d = 0; d < 6; ++d)
	{
		int type = rand() % 2; // 0 and 1

		gameobject[d].state = State::Non;
		gameobject[d].y = -100;
		gameobject[d].moveY = 3 * rampUp;
		gameobject[d].animation_frame = 0;
		gameobject[d].frameCount = 0;

		if (type == 0) //small energy
		{
			gameobject[d].imgIndex = 0;
			gameobject[d].score = 25;
			gameobject[d].energy = 25;
			gameobject[d].x = rand() % (480 - 60);
			gameobject[d].hitBase = ML::Box2D(0, 0, 60, 60);
		}

		else if (type == 1) //small sleepy
		{
			gameobject[d].imgIndex = 1;
			gameobject[d].score = 25;
			gameobject[d].energy = -25;
			gameobject[d].x = rand() % (480 - 60);
			gameobject[d].hitBase = ML::Box2D(0, 0, 60, 60);
		}

		else if (type == 2) //medium energy
		{
			gameobject[d].imgIndex = 2;
			gameobject[d].score = 50;
			gameobject[d].energy = 50;
			gameobject[d].x = rand() % (480 - 80);
			gameobject[d].hitBase = ML::Box2D(0, 0, 80, 80);
		}

		else if (type == 3) //medium sleepy
		{
			gameobject[d].imgIndex = 3;
			gameobject[d].score = 50;
			gameobject[d].energy = -50;
			gameobject[d].x = rand() % (480 - 80);
			gameobject[d].hitBase = ML::Box2D(0, 0, 80, 80);
		}

		else if (type == 4) //big energy
		{
			gameobject[d].imgIndex = 4;
			gameobject[d].score = 100;
			gameobject[d].energy = 100;
			gameobject[d].x = rand() % (480 - 100);
			gameobject[d].hitBase = ML::Box2D(0, 0, 100, 100);
		}

		else if (type == 5) //big sleepy
		{
			gameobject[d].imgIndex = 5;
			gameobject[d].score = 100;
			gameobject[d].energy = -100;
			gameobject[d].x = rand() % (480 - 100);
			gameobject[d].hitBase = ML::Box2D(0, 0, 100, 100);
		}
	}
}
//-----------------------------------------------------------------------------
//解放処理
//機能概要：プログラム終了時に１回実行される（素材などの解放を行う）
//-----------------------------------------------------------------------------
void  MyGameMain_Finalize()
{
	//targets
	for (int p = 0; p < 6; ++p)
	{
		image[p].reset();
	}

	//level layout
	img6.reset();
	img7.reset();
	img8.reset();
	img9.reset();

	//character
	img10.reset();

	//cursor
	img11.reset();

	//gameover
	img12.reset();

	//status filter
	img13.reset();
	img14.reset();
	img15.reset();
	img16.reset();

	mouse.reset();
	fontA.reset();

}
//-----------------------------------------------------------------------------
//更新処理
//機能概要：ゲームの１フレームに当たる処理
//-----------------------------------------------------------------------------
void  MyGameMain_UpDate()
{
	auto ms = mouse->GetState();
	posX = ms.pos.x;
	posY = ms.pos.y;


	//rampUp
	if (timer / 4000 > rampUp - 1)
	{
		rampUp = timer / 4000 + 1;
	}



	//gameover
	gameover = (energy >= 1000 || 0 >= energy);

	if (!gameover)
	{
		timer += 1;
		for (int u = 0; u < max_drink; u++)
		{
			if (gameobject[u].state == State::Normal)
			{
				gameobject[u].y += gameobject[u].moveY;

				//animation
				gameobject[u].frameCount++;
				if (gameobject[u].frameCount >= 10)
				{
					gameobject[u].animation_frame = (gameobject[u].animation_frame + 1) % 7;
					gameobject[u].frameCount = 0;
				}
			}
		}
	}

	//underdose
	if (energy > 0 && 500 >= energy)
	{
		energyTick++;
		if (energyTick >= 10) //10 frame per sec
		{
			energy -= 1 * rampUp;
			energyTick = 0;
		}
	}

	//overdose
	else if (energy < 1000 && 500 < energy)
	{
		energyTick++;
		if (energyTick >= 10) //10 frame per sec
		{
			energy += 1 * rampUp;
			energyTick = 0;

		}
	}



	//hands
	poshandY = poshandY + movementY;
	if (energy > 250 && 750 > energy) //still awake
	{
		if (poshandY >= 27) { movementY = -2; }
		else if (poshandY <= 0) { movementY = 2; }
	}

	else if (energy <= 250 && 0 < energy) //sleepy
	{
		if (poshandY >= 27) { movementY = -1; }
		else if (poshandY <= 0) { movementY = 1; }
	}

	else if (energy <= 0) //very sleepy
	{
		movementY = 0;
	}

	else if (energy >= 750 && 1000 > energy) //active
	{
		if (poshandY >= 27) { movementY = -4; }
		else if (poshandY <= 0) { movementY = 4; }
	}

	else if (energy >= 1000) // hyper active
	{
		if (poshandY >= 27) { movementY = -8; }
		else if (poshandY <= 0) { movementY = 8; }
	}

	//click
	if (!gameover)
	{
		for (int i = 0; i < max_drink; ++i) {
			//miss
			if (gameobject[i].y >= 300)
			{
				gameobject[i].state = State::Non;
			}

			if (ms.LB.down) {
				if (gameobject[i].state == State::Normal) {
					ML::Box2D hit = gameobject[i].hitBase;
					hit.x += gameobject[i].x;
					hit.y += gameobject[i].y;
					if (hit.x <= posX && posX < hit.x + hit.w &&
						hit.y <= posY && posY < hit.y + hit.h) {
						gameobject[i].state = State::Non;
						energy += gameobject[i].energy;
						score += gameobject[i].score;
					}
				}
			}
		}
	}

	//spawntimer
	spawntimer++;
	if (spawntimer >= 15)
	{
		spawntimer = 0;

		int type;

		//level4 big
		if (timer >= 12000) 
		{
			type = 4 + rand() % 6;
		}

		//level3 medium & big
		else if (timer >= 8000) 
		{
			type = 2 + rand() % 6;
		}

		//level2 small & medium
		else if (timer >= 4000) 
		{
			type = rand() % 4;
		}

		else //level1 small
		{
			type = rand() % 2;
		}

		for (int x = 0; x < max_drink; ++x)
		{
			if (gameobject[x].state == State::Non)
			{
				gameobject[x].moveY = 1 * rampUp;
				gameobject[x].state = State::Normal;
				gameobject[x].animation_frame = 0;
				gameobject[x].frameCount = 0;

				switch (type)
				{
				case 0: // small energy
					gameobject[x].imgIndex = 0;
					gameobject[x].score = 25;
					gameobject[x].energy = 25;
					gameobject[x].hitBase = ML::Box2D(0, 0, 60, 60);
					break;
				case 1: // small sleepy
					gameobject[x].imgIndex = 3;
					gameobject[x].score = 25;
					gameobject[x].energy = -25;
					gameobject[x].hitBase = ML::Box2D(0, 0, 60, 60);
					break;
				case 2: // medium energy
					gameobject[x].imgIndex = 1;
					gameobject[x].score = 50;
					gameobject[x].energy = 50;
					gameobject[x].hitBase = ML::Box2D(0, 0, 80, 80);
					break;
				case 3: // medium sleepy
					gameobject[x].imgIndex = 4;
					gameobject[x].score = 50;
					gameobject[x].energy = -50;
					gameobject[x].hitBase = ML::Box2D(0, 0, 80, 80);
					break;
				case 4: // big energy
					gameobject[x].imgIndex = 2;
					gameobject[x].score = 100;
					gameobject[x].energy = 100;
					gameobject[x].hitBase = ML::Box2D(0, 0, 100, 100);
					break;
				case 5: // big sleepy
					gameobject[x].imgIndex = 5;
					gameobject[x].score = 100;
					gameobject[x].energy = -100;
					gameobject[x].hitBase = ML::Box2D(0, 0, 100, 100);
					break;
				}

				gameobject[x].y = -gameobject[x].hitBase.h;
				gameobject[x].x = rand() % (480 - gameobject[x].hitBase.w);
				break;
			}
		}
	}
}


//-----------------------------------------------------------------------------
//描画処理
//機能概要：ゲームの１フレームに当たる表示処理 ２Ｄ
//-----------------------------------------------------------------------------
void  MyGameMain_Render2D()
{
	//room background img9
	ML::Box2D bgdraw = background[0];
	ML::Box2D bgsrc(0, 0, 480, 270);
	img9->Draw(bgdraw, bgsrc);

	//character status normal
	ML::Box2D charadraw(60, 20, 330, 270);
	ML::Box2D charasrc(660, 0, 330, 270);

	if (energy > 250 && 750 > energy) // still awake
	{
		charasrc.x = 660;
		charasrc.y = 0;
	}

	else if (energy <= 250 && 0 < energy) //sleepy
	{
		charadraw.y = 25;
		charasrc.x = 330;
		charasrc.y = 0;
	}

	else if (energy >= 750 && 1000 > energy) //active
	{
		charadraw.y = 15;
		charasrc.x = 0;
		charasrc.y = 270;
	}

	else if (energy <= 0) //very sleepy
	{
		charadraw.y = 35;
		charasrc.x = 0;
		charasrc.y = 0;
	}

	else if (energy >= 1000) // hyper active
	{
		charadraw.y = 5;
		charasrc.x = 330;
		charasrc.y = 270;
	}
	img10->Draw(charadraw, charasrc);

	//desk( y axis: 270 - 100 ) img8
	ML::Box2D deskdraw = background[1];
	ML::Box2D desksrc(0, 0, 480, 100);
	img8->Draw(deskdraw, desksrc);

	//hands
	ML::Box2D handsdraw(155, 210, 170, 110);
	ML::Box2D handssrc(0, 0, 170, 110);
	handsdraw.y = handsdraw.y + poshandY;
	img7->Draw(handsdraw, handssrc);

	//status
	if (energy <= 250 && 0 < energy) //sleepy
	{
		ML::Box2D sleepydraw = filter[0];
		ML::Box2D sleepysrc(0, 0, 480, 270);
		img13->Draw(sleepydraw, sleepysrc);
	}

	else if (energy >= 750 && 1000 > energy) //hyper
	{
		ML::Box2D hyperdraw = filter[1];
		ML::Box2D hypersrc(0, 0, 480, 270);
		img14->Draw(hyperdraw, hypersrc);
	}

	else if (energy <= 0) //deep sleepy
	{
		ML::Box2D dsleepydraw = filter[2];
		ML::Box2D dsleepysrc(0, 0, 480, 270);
		img15->Draw(dsleepydraw, dsleepysrc);
	}

	else if (energy >= 1000) // high hyper 
	{
		ML::Box2D hhyperdraw = filter[3];
		ML::Box2D hhypersrc(0, 0, 480, 270);
		img16->Draw(hhyperdraw, hhypersrc);
	}


	//gameobject
	if (!gameover)
	{
		for (int l = 0; l < max_drink; l++)
		{
			if (gameobject[l].state == State::Normal)
			{
				ML::Box2D draw = ML::Box2D(0, 0, gameobject[l].hitBase.w, gameobject[l].hitBase.h);
				draw.x += gameobject[l].x;
				draw.y += gameobject[l].y;

				//animation
				int frameWidth = 140;
				int frameHeight = 140;

				int frameX = gameobject[l].animation_frame % 3;
				int frameY = gameobject[l].animation_frame / 3;

				ML::Box2D src(frameX * frameWidth, frameY * frameHeight, frameWidth, frameHeight);
				image[gameobject[l].imgIndex]->Draw(draw, src);
			}
		}
	}

	//tv screen filter img6
	ML::Box2D filterdraw = background[2];
	ML::Box2D filtersrc(0, 0, 480, 270);
	img6->Draw(filterdraw, filtersrc);



	//text ui
	ML::Box2D energytextBox(0, 0, 240, 100);
	string energytext = "エネルギー：" + to_string(energy);
	if (energy >= 1000 || 0 >= energy) //gameover
	{
		fontA->Draw(energytextBox, energytext, ML::Color(1, 1, 1, 1));
	}

	else if (energy >= 500) //still awake
	{
		fontA->Draw(energytextBox, energytext, ML::Color(1, 0, 1, 1));
	}

	else if (energy < 500) //sleepy
	{
		fontA->Draw(energytextBox, energytext, ML::Color(1, 1, 0, 1));
	}

	//cursor
	ML::Box2D cursordraw(-10, -10, 35, 35);
	ML::Box2D cursorsrc(0, 0, 70, 70);

	cursordraw.x = cursordraw.x + posX;
	cursordraw.y = cursordraw.y + posY;

	img11->Draw(cursordraw, cursorsrc);

	//gameover
	if (gameover)
	{
		ML::Box2D overdraw(140, 10, 240, 100);
		ML::Box2D overscr(0, 0, 240, 100);

		img12->Draw(overdraw, overscr);
	}
	//score
	ML::Box2D scoretextBox(0, 20, 500, 200);
	string scoretext = "スコア:" + to_string(score);
	fontA->Draw(scoretextBox, scoretext, ML::Color(1.0f, 1.0f, 1.0f, 1.0f));

	//timer
	//ML::Box2D timertextBox(0, 40, 500, 200);
	//string timertext = "timer:" + to_string(timer);
	//fontA->Draw(timertextBox, timertext, ML::Color(1.0f, 1.0f, 1.0f, 1.0f));
}
