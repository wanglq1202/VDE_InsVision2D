#include"pch.h"
#include"distancepointellipse.h"



void MapPointInvert(float x, float y, float& newx, float& newy, float TranslationX, float TranslationY, float Rotation) {
	newx = (x - TranslationX) * cos(Rotation) + (y - TranslationY) * sin(Rotation);
	newy = -(x - TranslationX) * sin(Rotation) + (y - TranslationY)  * cos(Rotation);
}

void MapPoint(float x, float y, float& newx, float& newy, float TranslationX, float TranslationY, float Rotation) {
	newx = x * cos(Rotation) - y * sin(Rotation) + TranslationX;
	newy = x * sin(Rotation) + y * cos(Rotation) + TranslationY;
}

int InsidePointEllipse(float x, float y, InsEllipse ellipse) {
	if (ellipse.RadiusL < 1e-6 || ellipse.RadiusS < 1e-6) {
		return false;
	}

	//【实现1】
	// 计算点相对于椭圆中心的坐标，并考虑椭圆的旋转角度
	cv::Point2d delta = cv::Point2d(x, y) - ellipse.Center;

	float x1 = delta.x * cos(ellipse.angle) + delta.y * sin(ellipse.angle);
	float y1 = -delta.x * sin(ellipse.angle) + delta.y * cos(ellipse.angle);

	float result = (x1 * x1) / (ellipse.RadiusL * ellipse.RadiusL) + (y1 * y1) / (ellipse.RadiusS * ellipse.RadiusS);
	return result <= 1.0;  // 如果 result 小于等于 1，点在椭圆内部

}

float TangentPoint(float Rxcosroot, float Rysinrot, float x1, float y1)
{
	float dix = Rxcosroot - x1;
	float diy = Rysinrot - y1;
	return diy * diy + dix * dix;
}


float DistancePointEllipse2D(float x, float y, InsEllipse ellipse) {
	if (ellipse.RadiusL < Accurateness || ellipse.RadiusS < Accurateness) {
		return MaxDouble;
	}


	float Rx = ellipse.RadiusL;
	float Ry = ellipse.RadiusS;
	float TranslationX = ellipse.Center.x;
	float TranslationY = ellipse.Center.y;
	float Rotation = ellipse.angle;   // * Pai / 180.0
	//
	float ellipseX = 0;
	float ellipseY = 0;
	//
	float mDistance;
	//
	float newX = 0, newY = 0;
	float newEX, newEY;
	MapPointInvert(x, y, newX, newY, TranslationX, TranslationY, Rotation);




	//点在椭圆外部与点在椭圆内部分开处理
	if (InsidePointEllipse(x, y, ellipse) == 0) {


		//[1]如果点在椭圆外部
		if (newX == 0) {
			newEX = newX;
			if (newY < 0) {
				newEY = -Ry;
			}
			else {
				newEY = Ry;
			}
			mDistance = abs(y - newEY);
		}
		else if (newY == 0) {
			newEY = newY;
			if (newX < 0) {
				newEX = -Rx;
			}
			else {
				newEX = +Rx;
			}
			mDistance = abs(x - newEX);
		}
		else {
			float tolerance = 0.1; // 精度
			float rotStep = 5.0;
			float a = 1.0; // 初始迭代值
			a = atan2(newY, newX);
			//
			float delta = MaxFloat; // 迭代值变化量
			//
			float Rxcosa = Rx * cos(a);
			float Rysina = Ry * sin(a);
			//
			float f = TangentPoint(Rxcosa, Rysina, newX, newY);
			float smallest = f;
			float aNew = a;
			//
			float x_pre = Rxcosa;
			float y_pre = Rysina;
			float x_last = 0, y_last = 0;


			while (delta > tolerance)
			{
				if (rotStep == 0)
				{
					break;
				}
				float aL = aNew;
				float aR = aNew;

				float fL = MaxFloat;
				float fR = MaxFloat;
				while (abs(fL) >= abs(smallest))
				{

					aL = aL - rotStep;
					//
					float Rxcosa = Rx * cos(aL);
					float Rysina = Ry * sin(aL);
					//
					fL = TangentPoint(Rxcosa, Rysina, newX, newY);

					if (fL < smallest)
					{
						smallest = fL;
						aNew = aL;
						x_last = Rxcosa;
						y_last = Rysina;
					}
					if (fL >= smallest)
						break;

				}



				while (abs(fR) >= abs(smallest))
				{
					aR = aR + rotStep;
					//
					float Rxcosa = Rx * cos(aR);
					float Rysina = Ry * sin(aR);
					//
					fR = TangentPoint(Rxcosa, Rysina, newX, newY);

					if (fR < smallest)
					{
						smallest = fR;
						aNew = aR;
						x_last = Rxcosa;
						y_last = Rysina;
					}
					if (fR >= smallest)
						break;
				}


				rotStep = rotStep / 2.0000000000;

				delta = max(rotStep, smallest);
				delta = max(delta, abs(x_last - x_pre));
				delta = max(delta, abs(y_last - y_pre));
				x_pre = x_last;
				y_pre = y_last;


			}

			newEX = Rx * cos(aNew);
			newEY = Ry * sin(aNew);
			mDistance = sqrt(pow((newEX - newX), 2) + pow((newEY - newY), 2));
		}


		return mDistance;
	}
	else {
		//[2]如果点在椭圆内部
		if (newX == 0) {
			newEX = newX;
			if (newY < 0) {
				newEY = -Ry;
			}
			else {
				newEY = Ry;
			}
			mDistance = abs(y - newEY);
		}
		else if (newY == 0) {
			newEY = newY;
			if (newX < 0) {
				newEX = -Rx;
			}
			else {
				newEX = +Rx;
			}
			mDistance = abs(x - newEX);
		}
		else {
			float tolerance = 0.1; // 精度
			float rotStep = 5.0;
			float a = 1.0; // 初始迭代值
			a = atan2(newY, newX);
			//
			float delta = MaxFloat;// 迭代值变化量
			//
			float Rxcosa = Rx * cos(a);
			float Rysina = Ry * sin(a);
			//
			float f = TangentPoint(Rxcosa, Rysina, newX, newY);
			float smallest = f;
			float aNew = a;
			//
			float x_pre = Rxcosa;
			float y_pre = Rysina;
			float x_last = 0, y_last = 0;


			while (delta > tolerance)
			{
				if (rotStep == 0)
				{
					break;
				}
				float aL = aNew;
				float aR = aNew;

				float fL = MaxFloat;
				float fR = MaxFloat;
				while (abs(fL) >= abs(smallest))
				{

					aL = aL - rotStep;
					//
					float Rxcosa = Rx * cos(aL);
					float Rysina = Ry * sin(aL);
					//
					fL = TangentPoint(Rxcosa, Rysina, newX, newY);

					if (fL < smallest)
					{
						smallest = fL;
						aNew = aL;
						x_last = Rxcosa;
						y_last = Rysina;
					}
					if (fL >= smallest)
						break;

				}
				while (abs(fR) >= abs(smallest))
				{
					aR = aR + rotStep;
					//
					float Rxcosa = Rx * cos(aR);
					float Rysina = Ry * sin(aR);
					//
					fR = TangentPoint(Rxcosa, Rysina, newX, newY);

					if (fR < smallest)
					{
						smallest = fR;
						aNew = aR;
						x_last = Rxcosa;
						y_last = Rysina;
					}
					if (fR >= smallest)
						break;
				}


				rotStep = rotStep / 2.0000000000;

				delta = max(rotStep, smallest);
				delta = max(delta, abs(x_last - x_pre));
				delta = max(delta, abs(y_last - y_pre));
				x_pre = x_last;
				y_pre = y_last;


			}

			newEX = ellipse.RadiusL *cos(aNew);
			newEY = ellipse.RadiusS * sin(aNew);
			mDistance = sqrt(pow((newEX - newX), 2) + pow((newEY - newY), 2));
		}


		return -mDistance;
	}


}




