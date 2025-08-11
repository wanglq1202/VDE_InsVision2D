#include"pch.h"
#include"PMAlignTool.h"

//	按照Score分数进行从高到底的排序
int __cdecl TM_ComparisonFunction(const void *X, const void *Y)		//	一定要用__cdecl这个标识符
{
	MatchResult Dx = *(MatchResult *)X;
	MatchResult Dy = *(MatchResult *)Y;
	if (Dx.Score < Dy.Score)
		return +1;
	else if (Dx.Score > Dy.Score)
		return -1;
	else
		return 0;
}




static PointF Offset;

//  https://mangoroom.cn/opencv/sort-polygon-vertices-as-clockwise-or-anticlockwise.html
//	按照顺时针的方向进行排序
int __cdecl TM_ComparePolygonClockwise(const void *X, const void *Y)		//	一定要用__cdecl这个标识符
{
	PointF P1 = *(PointF *)X;
	PointF P2 = *(PointF *)Y;
	P1.X -= Offset.X, P1.Y -= Offset.Y;
	P2.X -= Offset.X, P2.Y -= Offset.Y;
	float Angle1 = TM_Atan2(P1.Y, P1.X);
	float Angle2 = TM_Atan2(P2.Y, P2.X);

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
	PointF P1 = *(PointF *)X;
	PointF P2 = *(PointF *)Y;
	P1.X -= Offset.X, P1.Y -= Offset.Y;
	P2.X -= Offset.X, P2.Y -= Offset.Y;
	float Angle1 = TM_Atan2(P1.Y, P1.X);
	float Angle2 = TM_Atan2(P2.Y, P2.X);

	if (Angle1 < Angle2)
		return +1;
	else if (Angle1 > Angle2)
		return -1;
	else
		return 0;
}

void TM_SortPolygon(PointF *Polygon, int Amount, bool Clockwise)
{
	//	计算多边形的质心
	//	以质心坐标作为参考基准，多边形顶点减去质心坐标，就可以将多边形转换为以质心作为原点的坐标表示
	Offset.X = Offset.Y = 0;
	for (int Y = 0; Y < Amount; Y++)
	{
		Offset.X += Polygon[Y].X;
		Offset.Y += Polygon[Y].Y;
	}
	Offset.X /= Amount;
	Offset.Y /= Amount;


	//quick_sort(Polygon, 0, Amount - 1);

	if (Clockwise == true)
		qsort(Polygon, Amount, sizeof Polygon[0], &TM_ComparePolygonClockwise);
	else
		qsort(Polygon, Amount, sizeof Polygon[0], &TM_ComparePolygonCounterClockwise);

}