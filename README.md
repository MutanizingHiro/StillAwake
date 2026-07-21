# StillAwake
ターゲットシューティング２Dゲーム作品である。エネルギードリンクを飲むと長く起きていられるが、飲みすぎてエネルギーが高くなり
すぎると心臓発作を引き起す。そのバランスを取るために、眠りドリンクを飲むとエネルギーが減る。ただし飲みすぎてエネルギーが低く
なりすぎると眠ってしまう。 

## 開発環境
使用エンジン：学校提供フレームワーク<br>
使用言語：C++<br>
開発期間：約1月間<br>
所要時間の概算 ：約40~45時間 （週3時間程度、正確な記録なし）<br>
外部アセット使用：なし<br>
AI活用：なし<br>
学校提供フレームワーク：あり<br>


## 担当範囲
-プログラマー<br>
-キャラクターデザイン<br>
-アニメーター<br>

## 主な実装
//ramp up(ゲームを長く遊ぶと、ドリンクターゲットセットが変化する。それに加えて、rampUpの値が  だんだん上がり、ドリンクの落下スピード（moveY）もだんだん上がる。<br>
```
if (timer / 4000 > rampUp - 1) {rampUp = timer / 4000 + 1;}

gameobject[x].moveY = 1 * rampUp;
gameobject[x].state = State::Normal;
gameobject[x].animation_frame = 0;
gameobject[x].frameCount = 0;
```

//underdose（エネルギーの値が500未満になると、エネルギードリンク（緑のドリンク）をクリックして　エネルギーを増やし、0を下回ってゲームオーバーにならないようにする。）<br>
```
if (energy > 0 && 500 >= energy)
{
	energyTick++;
	if (energyTick >= 10) //10 frame per sec {
		energy -= 1 * rampUp;
		energyTick = 0;
	}
}
```

//overdose(エネルギーの値が500以上になると、眠りドリンク（赤いドリンク）を　クリックしてエネルギーを減らし、1000を超えてゲームオーバーにならないようにする。）<br>
```
else if (energy < 1000 && 500 < energy)
{
	energyTick++;<br>
	if (energyTick >= 10) //10 frame per sec
  {
		energy += 1 * rampUp;
		energyTick = 0;
	}
}
```

ドリンクターゲットのクリック判定は教科書のリファレンスを参考にしているが、クリック後のエネルギー増減ロジックや、rampUp
との連動によるゲームバランス調整は独自に実装している。
```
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
```


## リンク
-https://drive.google.com/drive/folders/13thpF9appKjiEgs3rOJ5WmfS1_-QOFdY?usp=drive_link
