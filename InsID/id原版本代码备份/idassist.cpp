#include"pch.h"
#include"idassist.h"




cv::Point2f  TM_GetRotatePoint(cv::Point2f Center, cv::Point2f P, float Angle)
{
	cv::Point2f Out;
	float SinValue = sinf(Angle);
	float CosValue = cosf(Angle);
	float OffsetX = P.x - Center.x;
	float OffsetY = P.y - Center.y;
	Out.x = CosValue * OffsetX - SinValue * OffsetY + Center.x;
	Out.y = SinValue * OffsetX + CosValue * OffsetY + Center.y;;
	return Out;
}




//	以Center点为中心坐标，顺时针旋转矩形
void TM_GetRotateRectanglePoint(cv::Point2f Center, cv::Point2f *Corner, int Width, int Height, float Angle)
{
	cv::Point2f P;
	float HalfW = Width * 0.5f, HalfH = Height * 0.5f;
	P.x = Center.x - HalfW, P.y = Center.y - HalfH;
	Corner[0] = TM_GetRotatePoint(Center, P, Angle);		//	左上角
	P.x = Center.x + HalfW, P.y = Center.y - HalfH;
	Corner[1] = TM_GetRotatePoint(Center, P, Angle);		//	右上角	
	P.x = Center.x + HalfW, P.y = Center.y + HalfH;
	Corner[2] = TM_GetRotatePoint(Center, P, Angle);		//	右下角
	P.x = Center.x - HalfW, P.y = Center.y + HalfH;
	Corner[3] = TM_GetRotatePoint(Center, P, Angle);		//	左下角
}


//	P1， P2里的坐标点也要求按照顺时针排序的
struct LineF {
	cv::Point2f Start;
	cv::Point2f End;
};

float TM_VectorCross2d(cv::Point2f A, cv::Point2f B)
{
	return A.x * B.y - A.y * B.x;
}

//
bool  TM_LineCross(LineF Line1, LineF Line2, cv::Point2f &CrossPoint)
{
	cv::Point2f CA, BA, DA, BC, DC, AC;

	cv::Point2f A = Line1.Start, B = Line1.End;
	cv::Point2f C = Line2.Start, D = Line2.End;

	BA.x = B.x - A.x, BA.y = B.y - A.y;
	CA.x = C.x - A.x, CA.y = C.y - A.y;
	DA.x = D.x - A.x, DA.y = D.y - A.y;

	//  两个三角形的面积同号则不相交，如果加上等号，即>=0，则表示其中一个为0
	//	此时其中一条线段端点落在另一条线段上，这个看情况决定是否要加上
	if (TM_VectorCross2d(CA, BA) * TM_VectorCross2d(DA, BA) > 0)
	{
		return false;
	}

	//	分开写，减少一些判断
	BC.x = B.x - C.x, BC.y = B.y - C.y;
	DC.x = D.x - C.x, DC.y = D.y - C.y;
	AC.x = A.x - C.x, AC.y = A.y - C.y;

	if (TM_VectorCross2d(BC, DC) * TM_VectorCross2d(AC, DC) > 0)
	{
		return false;
	}

	float X1 = A.x, Y1 = A.y;
	float X2 = B.x, Y2 = B.y;
	float X3 = C.x, Y3 = C.y;
	float X4 = D.x, Y4 = D.y;
	float K = (X1 - X2) * (Y3 - Y4) - (Y1 - Y2) * (X3 - X4);

	if (K != 0)			//  不共线
	{
		float InvK = 1.0f / K;
		CrossPoint.x = ((X1 * Y2 - Y1 * X2) * (X3 - X4) - (X1 - X2) * (X3 * Y4 - Y3 * X4)) * InvK;
		CrossPoint.y = ((X1 * Y2 - Y1 * X2) * (Y3 - Y4) - (Y1 - Y2) * (X3 * Y4 - Y3 * X4)) * InvK;
		return true;
	}
	return false;
}

bool TM_IsPointInsidePolygon(cv::Point2f P, cv::Point2f *Polygon, int Amount)
{
	bool InSide = false;
	float MinX = 100000000000.0f;
	//	求得当前多边形的最小X坐标
	for (int Y = 0; Y < Amount; Y++)
	{
		if (MinX > Polygon[Y].x) MinX = Polygon[Y].x;
	}
	// 做一条从Point到多边形最左端位置的水平(y保持不变)射线,注意终点的X坐标要在MinX的基础上减1
	LineF AssistL;
	AssistL.Start.x = P.x, AssistL.Start.y = P.y;
	AssistL.End.x = MinX - 1, AssistL.End.y = P.y;

	for (int Y = 0; Y < Amount; Y++)
	{
		LineF CurrentL;
		//	构建当前的线条数据
		CurrentL.Start.x = Polygon[Y].x;
		CurrentL.Start.y = Polygon[Y].y;
		if (Y != Amount - 1)
		{
			CurrentL.End.x = Polygon[Y + 1].x;
			CurrentL.End.y = Polygon[Y + 1].y;
		}
		else   //	构成一个闭环
		{
			CurrentL.End.x = Polygon[0].x;
			CurrentL.End.y = Polygon[0].y;
		}
		//  为了排除特殊情况,只有在线段的一个端点在射线下方，另一个端点在射线上方或者射线上的时候，才认为线段与射线相交
		if ((min(CurrentL.Start.y, CurrentL.End.y) < P.y) && (max(CurrentL.Start.y, CurrentL.End.y) >= P.y))
		{
			cv::Point2f Cross;
			bool Flag = TM_LineCross(AssistL, CurrentL, Cross);
			//	相交且交点坐标在起点的左边
			if ((Flag == true) && (Cross.x <= P.x))
			{
				InSide = !InSide;		//	奇	偶  奇	偶
			}
		}
	}
	return InSide;
}





void  TM_IntersectionPolygon(cv::Point2f *P1, cv::Point2f *P2, cv::Point2f *P, int Amount1, int Amount2, int &Amount)
{
	Amount = 0;
	//	1、通过枚举box1和box2的各条边界，求box1和box2的交点
	for (int Y = 0; Y < Amount1; Y++)
	{
		LineF C1;
		C1.Start.x = P1[Y].x;
		C1.Start.y = P1[Y].y;
		if (Y != Amount1 - 1)
		{
			C1.End.x = P1[Y + 1].x;
			C1.End.y = P1[Y + 1].y;
		}
		else
		{
			C1.End.x = P1[0].x;
			C1.End.y = P1[0].y;
		}
		for (int X = 0; X < Amount2; X++)
		{
			LineF C2;
			C2.Start.x = P2[X].x;
			C2.Start.y = P2[X].y;
			if (X != Amount2 - 1)
			{
				C2.End.x = P2[X + 1].x;
				C2.End.y = P2[X + 1].y;
			}
			else
			{
				C2.End.x = P2[0].x;
				C2.End.y = P2[0].y;
			}
			cv::Point2f Cross;
			bool Flag = TM_LineCross(C1, C2, Cross);
			if (Flag == true)
			{
				P[Amount].x = Cross.x;
				P[Amount].y = Cross.y;
				Amount++;
			}
		}
	}
	//	2、求box1在box2内部的点
	for (int Y = 0; Y < Amount1; Y++)
	{
		if (TM_IsPointInsidePolygon(P1[Y], P2, Amount2) == true)
		{
			P[Amount].x = P1[Y].x;
			P[Amount].y = P1[Y].y;
			Amount++;
		}
	}
	//	3、求box2在box1内部的点
	for (int Y = 0; Y < Amount2; Y++)
	{
		if (TM_IsPointInsidePolygon(P2[Y], P1, Amount1) == true)
		{
			P[Amount].x = P2[Y].x;
			P[Amount].y = P2[Y].y;
			Amount++;
		}
	}
}

static cv::Point2f Offset;

//	按照顺时针的方向进行排序
int __cdecl TM_ComparePolygonClockwise(const void *X, const void *Y)		//	一定要用__cdecl这个标识符
{
	cv::Point2f P1 = *(cv::Point2f *)X;
	cv::Point2f P2 = *(cv::Point2f *)Y;
	P1.x -= Offset.x, P1.y -= Offset.y;
	P2.x -= Offset.x, P2.y -= Offset.y;
	float Angle1 = atan2(P1.y, P1.x);
	float Angle2 = atan2(P2.y, P2.x);

	if (Angle1 > Angle2)
		return +1;
	else if (Angle1 < Angle2)
		return -1;
	else
		return 0;
}

//	按照逆时针的方向进行排序
int __cdecl TM_ComparePolygonCounterClockwise(const void *X, const void *Y)		//	一定要用__cdecl这个标识符
{
	cv::Point2f P1 = *(cv::Point2f *)X;
	cv::Point2f P2 = *(cv::Point2f *)Y;
	P1.x -= Offset.x, P1.y -= Offset.y;
	P2.x -= Offset.x, P2.y -= Offset.y;
	float Angle1 = atan2(P1.y, P1.x);
	float Angle2 = atan2(P2.y, P2.x);

	if (Angle1 < Angle2)
		return +1;
	else if (Angle1 > Angle2)
		return -1;
	else
		return 0;
}

void TM_SortPolygon(cv::Point2f *Polygon, int Amount, bool Clockwise)
{
	//	计算多边形的质心
	//	以质心坐标作为参考基准，多边形顶点减去质心坐标，就可以将多边形转换为以质心作为原点的坐标表示
	Offset.x = Offset.y = 0;
	for (int Y = 0; Y < Amount; Y++)
	{
		Offset.x += Polygon[Y].x;
		Offset.y += Polygon[Y].y;
	}
	Offset.x /= Amount;
	Offset.y /= Amount;


	//quick_sort(Polygon, 0, Amount - 1);

	if (Clockwise == true)
		qsort(Polygon, Amount, sizeof Polygon[0], &TM_ComparePolygonClockwise);
	else
		qsort(Polygon, Amount, sizeof Polygon[0], &TM_ComparePolygonCounterClockwise);

}


//	使用向量叉乘计算多边形面积，前提是多边形所有点按顺时针顺序排列
float TM_GetPolygonArea(cv::Point2f *Polygon, int Amount)
{
	float Area = 0;
	for (int Y = 0; Y < Amount; Y++)
	{
		cv::Point2f Start, End;
		Start.x = Polygon[Y].x;
		Start.y = Polygon[Y].y;
		if (Y != Amount - 1)
		{
			End.x = Polygon[Y + 1].x;
			End.y = Polygon[Y + 1].y;
		}
		else
		{
			End.x = Polygon[0].x;
			End.y = Polygon[0].y;
		}

		Area += TM_VectorCross2d(Start, End);
	}
	return abs(Area * 0.5f);
}




//计算两个匹配框的重叠面积，用于筛选结果重叠度
float TM_GetOverlapRectangleArea(cv::Point2f C1, int W1, int H1, float A1, cv::Point2f C2, int W2, int H2, float A2)
{
	int Amount = 0;
	cv::Point2f P1[4], P2[4], P[20];				//	如果 P1和P2完全相同，执行TM_IntersectionPolygon后，返回的Amount为最大可能到16，可以通过修改TM_LineCross的判断条件改为>=解决
	TM_GetRotateRectanglePoint(C1, P1, W1, H1, A1);
	TM_GetRotateRectanglePoint(C2, P2, W2, H2, A2);
	TM_IntersectionPolygon(P1, P2, P, 4, 4, Amount);
	if (Amount != 0)
	{
		//	对结果顺时针排序
		TM_SortPolygon(P, Amount, true);
		return TM_GetPolygonArea(P, Amount);
	}
	else
	{
		return 0;
	}
}






