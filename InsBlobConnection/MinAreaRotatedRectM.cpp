#include "pch.h"
#include "MinAreaRotatedRectM.h"


int  sort_xy(void const *a, void const *b)
{
	cv::Point2d *pa, *pb;

	pa = (cv::Point2d *) a;
	pb = (cv::Point2d *) b;

	if (pa->x < pb->x) return -1;
	if (pa->x > pb->x) return 1;

	if (pa->y < pb->y) return -1;
	if (pa->y > pb->y) return 1;

	return 0;
}





// 比较函数，按照 x 坐标升序排序，如果 x 相同，则按照 y 坐标升序排序
static bool comparePoints(const cv::Point2d& a, const cv::Point2d& b) {
	if (a.x < b.x)
		return true;
	else if (a.x > b.x)
		return false;
	else
		return a.y < b.y;
}



#define  INS_CMP(a,b)    (((a) > (b)) - ((a) < (b)))
#define  INS_SIGN(a)     INS_CMP((a),0)

template<typename _Tp>
struct CHullCmpPoints_ins
{
	bool operator()(const cv::Point_<_Tp>* p1, const cv::Point_<_Tp>* p2) const
	{
		if (p1->x != p2->x)
			return p1->x < p2->x;
		if (p1->y != p2->y)
			return p1->y < p2->y;
		return p1 < p2;
	}
};

template<typename _Tp, typename _DotTp>
static int Sklansky_ins(cv::Point_<_Tp>** array, int start, int end, int* stack, int nsign, int sign2)
{
	int incr = end > start ? 1 : -1;
	// prepare first triangle
	int pprev = start, pcur = pprev + incr, pnext = pcur + incr;
	int stacksize = 3;

	if (start == end ||
		(array[start]->x == array[end]->x &&
			array[start]->y == array[end]->y))
	{
		stack[0] = start;
		return 1;
	}

	stack[0] = pprev;
	stack[1] = pcur;
	stack[2] = pnext;

	end += incr; // make end = afterend

	while (pnext != end)
	{
		// check the angle p1,p2,p3
		_Tp cury = array[pcur]->y;
		_Tp nexty = array[pnext]->y;
		_Tp by = nexty - cury;

		if (INS_SIGN(by) != nsign)
		{
			_Tp ax = array[pcur]->x - array[pprev]->x;
			_Tp bx = array[pnext]->x - array[pcur]->x;
			_Tp ay = cury - array[pprev]->y;
			_DotTp convexity = (_DotTp)ay*bx - (_DotTp)ax*by; // if >0 then convex angle

			if (INS_SIGN(convexity) == sign2 && (ax != 0 || ay != 0))
			{
				pprev = pcur;
				pcur = pnext;
				pnext += incr;
				stack[stacksize] = pnext;
				stacksize++;
			}
			else
			{
				if (pprev == start)
				{
					pcur = pnext;
					stack[1] = pcur;
					pnext += incr;
					stack[2] = pnext;
				}
				else
				{
					stack[stacksize - 2] = pnext;
					pcur = pprev;
					pprev = stack[stacksize - 4];
					stacksize--;
				}
			}
		}
		else
		{
			pnext += incr;
			stack[stacksize - 1] = pnext;
		}
	}

	return --stacksize;
}




void convexHull_ins(cv::InputArray _points, cv::OutputArray _hull, bool clockwise, bool returnPoints)
{

	CV_Assert(_points.getObj() != _hull.getObj());
	cv::Mat points = _points.getMat();
	int i, total = points.checkVector(2), depth = points.depth(), nout = 0;
	int miny_ind = 0, maxy_ind = 0;
	CV_Assert(total >= 0 && (depth == CV_32F || depth == CV_32S));

	if (total == 0)
	{
		_hull.release();
		return;
	}

	returnPoints = !_hull.fixedType() ? returnPoints : _hull.type() != CV_32S;

	bool is_float = depth == CV_32F;
	cv::AutoBuffer<cv::Point*> _pointer(total);
	cv::AutoBuffer<int> _stack(total + 2), _hullbuf(total);
	cv::Point** pointer = _pointer.data();
	cv::Point2f** pointerf = (cv::Point2f**)pointer;
	cv::Point* data0 = points.ptr<cv::Point>();
	int* stack = _stack.data();
	int* hullbuf = _hullbuf.data();

	CV_Assert(points.isContinuous());

	for (i = 0; i < total; i++)
		pointer[i] = &data0[i];

	// sort the point set by x-coordinate, find min and max y
	if (!is_float)
	{
		std::sort(pointer, pointer + total, CHullCmpPoints_ins<int>());
		for (i = 1; i < total; i++)
		{
			int y = pointer[i]->y;
			if (pointer[miny_ind]->y > y)
				miny_ind = i;
			if (pointer[maxy_ind]->y < y)
				maxy_ind = i;
		}
	}
	else
	{
		std::sort(pointerf, pointerf + total, CHullCmpPoints_ins<float>());
		for (i = 1; i < total; i++)
		{
			float y = pointerf[i]->y;
			if (pointerf[miny_ind]->y > y)
				miny_ind = i;
			if (pointerf[maxy_ind]->y < y)
				maxy_ind = i;
		}
	}

	if (pointer[0]->x == pointer[total - 1]->x &&
		pointer[0]->y == pointer[total - 1]->y)
	{
		hullbuf[nout++] = 0;
	}
	else
	{
		// upper half
		int *tl_stack = stack;
		int tl_count = !is_float ?
			Sklansky_ins<int, int64>(pointer, 0, maxy_ind, tl_stack, -1, 1) :
			Sklansky_ins<float, double>(pointerf, 0, maxy_ind, tl_stack, -1, 1);
		int *tr_stack = stack + tl_count;
		int tr_count = !is_float ?
			Sklansky_ins<int, int64>(pointer, total - 1, maxy_ind, tr_stack, -1, -1) :
			Sklansky_ins<float, double>(pointerf, total - 1, maxy_ind, tr_stack, -1, -1);

		// gather upper part of convex hull to output
		if (!clockwise)
		{
			std::swap(tl_stack, tr_stack);
			std::swap(tl_count, tr_count);
		}

		for (i = 0; i < tl_count - 1; i++)
			hullbuf[nout++] = int(pointer[tl_stack[i]] - data0);
		for (i = tr_count - 1; i > 0; i--)
			hullbuf[nout++] = int(pointer[tr_stack[i]] - data0);
		int stop_idx = tr_count > 2 ? tr_stack[1] : tl_count > 2 ? tl_stack[tl_count - 2] : -1;

		// lower half
		int *bl_stack = stack;
		int bl_count = !is_float ?
			Sklansky_ins<int, int64>(pointer, 0, miny_ind, bl_stack, 1, -1) :
			Sklansky_ins<float, double>(pointerf, 0, miny_ind, bl_stack, 1, -1);
		int *br_stack = stack + bl_count;
		int br_count = !is_float ?
			Sklansky_ins<int, int64>(pointer, total - 1, miny_ind, br_stack, 1, 1) :
			Sklansky_ins<float, double>(pointerf, total - 1, miny_ind, br_stack, 1, 1);

		if (clockwise)
		{
			std::swap(bl_stack, br_stack);
			std::swap(bl_count, br_count);
		}

		if (stop_idx >= 0)
		{
			int check_idx = bl_count > 2 ? bl_stack[1] :
				bl_count + br_count > 2 ? br_stack[2 - bl_count] : -1;
			if (check_idx == stop_idx || (check_idx >= 0 &&
				pointer[check_idx]->x == pointer[stop_idx]->x &&
				pointer[check_idx]->y == pointer[stop_idx]->y))
			{
				// if all the points lie on the same line, then
				// the bottom part of the convex hull is the mirrored top part
				// (except the exteme points).
				bl_count = MIN(bl_count, 2);
				br_count = MIN(br_count, 2);
			}
		}

		for (i = 0; i < bl_count - 1; i++)
			hullbuf[nout++] = int(pointer[bl_stack[i]] - data0);
		for (i = br_count - 1; i > 0; i--)
			hullbuf[nout++] = int(pointer[br_stack[i]] - data0);

		// try to make the convex hull indices form
		// an ascending or descending sequence by the cyclic
		// shift of the output sequence.
		if (nout >= 3)
		{
			int min_idx = 0, max_idx = 0, lt = 0;
			for (i = 1; i < nout; i++)
			{
				int idx = hullbuf[i];
				lt += hullbuf[i - 1] < idx;
				if (lt > 1 && lt <= i - 2)
					break;
				if (idx < hullbuf[min_idx])
					min_idx = i;
				if (idx > hullbuf[max_idx])
					max_idx = i;
			}
			int mmdist = std::abs(max_idx - min_idx);
			if ((mmdist == 1 || mmdist == nout - 1) && (lt <= 1 || lt >= nout - 2))
			{
				int ascending = (max_idx + 1) % nout == min_idx;
				int i0 = ascending ? min_idx : max_idx, j = i0;
				if (i0 > 0)
				{
					for (i = 0; i < nout; i++)
					{
						int curr_idx = stack[i] = hullbuf[j];
						int next_j = j + 1 < nout ? j + 1 : 0;
						int next_idx = hullbuf[next_j];
						if (i < nout - 1 && (ascending != (curr_idx < next_idx)))
							break;
						j = next_j;
					}
					if (i == nout)
						memcpy(hullbuf, stack, nout * sizeof(hullbuf[0]));
				}
			}
		}
	}

	if (!returnPoints)
		cv::Mat(nout, 1, CV_32S, hullbuf).copyTo(_hull);
	else
	{
		_hull.create(nout, 1, CV_MAKETYPE(depth, 2));
		cv::Mat hull = _hull.getMat();
		size_t step = !hull.isContinuous() ? hull.step[0] : sizeof(cv::Point);
		for (i = 0; i < nout; i++)
			*(cv::Point*)(hull.ptr() + i * step) = data0[hullbuf[i]];
	}
}









void MinAreaRotatedRectM::run(ccInsPoint*points, int n, cv::RotatedRect& minarearect) {
	vector<cv::Point2f> in(n);
	//
	for (int j = 0; j < n; j++) {
		in[j].x = points[j].X;
		in[j].y = points[j].Y;
	}
	// 根据凸包索引获取凸包的点集
	std::vector<int> hullIndices;
	convexHull_ins(in, hullIndices, false, true);
	// 
	vector<cv::Point2d> out_hull;
	for (int index : hullIndices) {
		out_hull.push_back(in[index]);
	}
	//
	vector<cv::Point2d> mb_rect(4);
	this->MInBoundRect(out_hull, out_hull.size(), mb_rect);
	cv::Point2d  center = (mb_rect[0] + mb_rect[1] + mb_rect[2] + mb_rect[3]) / 4;
	double width = this->distance_pp(mb_rect[0], mb_rect[1]);
	double height = this->distance_pp(mb_rect[1], mb_rect[2]);
	double angle = this->line_angle(mb_rect[0], mb_rect[1]);
	minarearect = cv::RotatedRect(center, cv::Size2d(width, height), RAD2DEG(angle));
	//
	return;
}






int  MinAreaRotatedRectM::rotatingCaliper(vector<cv::Point2d>& Q, int N, int& i0, double&cosAng0, int&i1, double&cosAng1)
{
	int i0next, i1next, i0nnext, i1nnext;
	cv::Point2d E0, E1, EE0, EE1, minus_E0, minus_E1;

	i0next = (i0 + 1) % N;
	i1next = (i1 + 1) % N;

	E0.x = Q[i0next].x - Q[i0].x;
	E0.y = Q[i0next].y - Q[i0].y;
	E1.x = Q[i1next].x - Q[i1].x;
	E1.y = Q[i1next].y - Q[i1].y;

	if (cosAng0 > cosAng1) {          //i0꼭지점을 포함하는 평행선분0이 다음변과 이루는 각이 작음
		i0nnext = (i0next + 1) % N;
		EE0.x = Q[i0nnext].x - Q[i0next].x;
		EE0.y = Q[i0nnext].y - Q[i0next].y;
		cosAng0 = COS(EE0, E0);    //i0에서는 다음변과 이루는 각도를 갱신;
		minus_E0.x = -E0.x;
		minus_E0.y = -E0.y;
		cosAng1 = COS(E1, minus_E0);    //i1에서는 평행선분0와 이루는 각도를 계산(방향주의);
		i0 = i0next;                         //i0는 다음꼭지점으로 이동;
		return 0;
	}
	else {                                //i1꼭지점을 포함하는 평행선분1이 다음변과 이루는 각이 작음.
		i1nnext = (i1next + 1) % N;
		EE1.x = Q[i1nnext].x - Q[i1next].x;
		EE1.y = Q[i1nnext].y - Q[i1next].y;
		cosAng1 = COS(EE1, E1);   //i1에서는 다음변과 이루는 각도를 갱신;
		minus_E1.x = -E1.x;
		minus_E1.y = -E1.y;
		cosAng0 = COS(E0, minus_E1);    //i0에서는 평행선분1과 이루는 각도를 계산(방향역시주의);
		i1 = i1next;                        //i1은 다음 꼭지점으로 이동;
		return 1;
	}

}




void  MinAreaRotatedRectM::initCaliper(vector<cv::Point2d>& Q, int& N, int& i0, double& cosAng0, int& i1, double& cosAng1)
{
	int maxy, miny, i, ccw;
	cv::Point2d E0, E1, N0, minus_N0;

	i0 = i1 = 0;
	maxy = Q[0].y, miny = Q[0].y;
	for (i = 1; i < N; i++) {
		if (Q[i].y < miny) { miny = Q[i].y; i0 = i; }
		if (Q[i].y > maxy) { maxy = Q[i].y; i1 = i; }
	}

	E0.x = Q[(i0 + 1) % N].x - Q[i0].x;
	E0.y = Q[(i0 + 1) % N].y - Q[i0].y;

	E1.x = Q[(i1 + 1) % N].x - Q[i1].x;
	E1.y = Q[(i1 + 1) % N].y - Q[i1].y;
	N0.x = 1; N0.y = 0;

	ccw = (Q[2].y - Q[1].y)*(Q[1].x - Q[0].x) - (Q[2].x - Q[1].x)*(Q[1].y - Q[0].y);

	if (ccw < 0) { //convex hull이 CW인 경우;
		N0.x = -N0.x;
		N0.y = -N0.y;
	}
	cosAng0 = COS(E0, N0);
	minus_N0.x = -N0.x;
	minus_N0.y = -N0.y;
	cosAng1 = COS(E1, minus_N0);

}





double  MinAreaRotatedRectM::rcBoundBox(vector<cv::Point2d>& Q, int N, int a, int b, int c, vector<cv::Point2d>& rect)   //bounding box

{   //index을 순환구조를 갖도록 해야한다(자료구조를 환형으로 바꾸면 해결);

	cv::Point2d U, V, P, M;
	double unorm, bmax_proj, amin_proj, v, w, height, width;
	int i, ibmax, iamin;

	U.x = Q[b].x - Q[a].x;
	U.y = Q[b].y - Q[a].y;

	V.x = Q[c].x - Q[b].x;
	V.y = Q[c].y - Q[b].y;

	unorm = U.x*U.x + U.y*U.y;

	if (c < b) c += N;

	bmax_proj = 0;
	ibmax = b;
	for (i = b + 1; i <= c; i++) {          //U 방향으로 가장 멀리 떨어진(+) 꼭지점을 찾음
		P.x = Q[i%N].x - Q[b].x;
		P.y = Q[i%N].y - Q[b].y;
		v = (U.x*P.x + U.y*P.y);
		if (v > bmax_proj) {
			ibmax = i;
			bmax_proj = v;
		}
	}
	//rect[1]=Q[b]+POINT(bmax_proj*U.x/unorm,bmax_proj*U.y/unorm);
	rect[1].x = Q[b].x + bmax_proj * U.x / unorm;
	rect[1].y = Q[b].y + bmax_proj * U.y / unorm;

	ibmax %= N;

	if (a < c) a += N;
	iamin = a;
	amin_proj = 0;             //-U방향으로 가장 멀리 떨어진(-)꼭지점을 찾음;
	for (i = a - 1; i >= c; i--) {
		P.x = Q[i%N].x - Q[a%N].x;
		P.y = Q[i%N].y - Q[a%N].y;
		v = (U.x*P.x + U.y*P.y);
		if (v < amin_proj) {
			iamin = i;
			amin_proj = v;
		}
	}
	//rect[0]=Q[a%N]+POINT(amin_proj*U.x/unorm,amin_proj*U.y/unorm);
	rect[0].x = Q[a%N].x + amin_proj * U.x / unorm;
	rect[0].y = Q[a%N].y + amin_proj * U.y / unorm;

	iamin %= N;

	//anti-podal 점에서 U에 수직인 벡터를 만듬;
	w = V.x*U.x + V.y*U.y;
	//M = V - POINT(w*U.x/unorm,w*U.y/unorm);
	M.x = V.x - w * U.x / unorm;
	M.y = V.y - w * U.y / unorm;

	rect[2].x = rect[1].x + M.x;
	rect[2].y = rect[1].y + M.y;
	rect[3].x = rect[0].x + M.x;
	rect[3].y = rect[0].y + M.y;

	//height = dist2line(Q[b],Q[a%N],Q[c%N]);
	height = this->distance_pp(rect[0], rect[3]);
	width = this->distance_pp(rect[0], rect[1]);

	return width*height;

}






void  MinAreaRotatedRectM::MInBoundRect(vector<cv::Point2d>& Q, int N, vector<cv::Point2d>& mb_rect)
{

	int i0_old, i1_old, i0, i1, i, i0_start, i1_start, val, k;
	double cosAng0, cosAng1, area, area_min = 1E20;
	vector<cv::Point2d> rect(4);

	initCaliper(Q, N, i0, cosAng0, i1, cosAng1);
	//printf("i0, cosAng0 -- %d %f \n", i0, cosAng0);
	//printf("i1, cosAng1 -- %d %f \n", i1, cosAng1);
	i0_start = i0;
	i1_start = i1;
	while (1) {
		i0_old = i0; i1_old = i1;
		val = rotatingCaliper(Q, N, i0, cosAng0, i1, cosAng1);
		if (val == 0) {
			area = rcBoundBox(Q, N, i0_old, i0, i1, rect);
			if (area < area_min) {
				area_min = area;
				for (i = 0; i < 4; i++) {
					mb_rect[i].x = rect[i].x;
					mb_rect[i].y = rect[i].y;
				}
			}
			//printf ("i0, area-- %d %f \n", i0, area);
			if (i0 == i0_start) return;
		}
		else {
			area = rcBoundBox(Q, N, i1_old, i1, i0, rect);
			if (area < area_min) {
				area_min = area;
				for (i = 0; i < 4; i++) {
					mb_rect[i].x = rect[i].x;
					mb_rect[i].y = rect[i].y;
				}
			}
			//printf ("i1, area-- %d %f \n", i1, area);
			if (i1 == i1_start) return;
		}
	}

}







double  MinAreaRotatedRectM::ccw(cv::Point2d p1, cv::Point2d p2, cv::Point2d p3)
{
	return (p2.x - p1.x)*(p3.y - p1.y) - (p2.y - p1.y)*(p3.x - p1.x);
}





void  MinAreaRotatedRectM::convex_hull(vector<cv::Point2d>& points, vector<cv::Point2d>& out_hull, int& out_hullsize)
{
	//vector<Point2d> hull;
	int i, t, k = 0;
	int npoints = points.size();

	//hull = out_hull;

	/* lower hull */
	for (i = 0; i < npoints; ++i) {
		while (k >= 2 && ccw(out_hull[k - 2], out_hull[k - 1], points[i]) <= 0) {
			--k;
			
		}
		out_hull[k] = points[i];
		k++;
		
	}

	/* upper hull */
	for (i = npoints - 2, t = k + 1; i >= 0; --i) {
		while (k >= t && ccw(out_hull[k - 2], out_hull[k - 1], points[i]) <= 0) {
			--k; 
		}
		out_hull[k] = points[i];
		k++;
	}

	//out_hull = hull;
	out_hullsize = k;
}


//
double  MinAreaRotatedRectM::distance_pp(cv::Point2d p1, cv::Point2d p2) {
	return sqrt((p1.x - p2.x)*(p1.x - p2.x) + (p1.y - p2.y)*(p1.y - p2.y));
}



double MinAreaRotatedRectM::line_angle(cv::Point2d Point1, cv::Point2d Point2) {
	////【实现1】
	//double angle = 0;
	//if (abs(Point1.x - Point2.x) != 0 &&
	//	abs((Point1.y - Point2.y) / (Point1.x - Point2.x)) < 10000) {
	//	//斜线
	//	angle = (double)atan2((Point1.y - Point2.y), (Point1.x - Point2.x));  // * 180 / 3.1415926
	//}
	//else {
	//	//垂直于y轴
	//	angle = PI / 2;
	//}
	//if (angle < 0) {
	//	angle += PI;
	//}
	//return angle;


	//【实现2】
	double angle = 0;
	if (abs(Point1.x - Point2.x) != 0 && abs((Point1.y - Point2.y) / (Point1.x - Point2.x)) < 1e10) {
		//斜线
		angle = (double)atan2((Point2.y - Point1.y), (Point2.x - Point1.x));
	}
	else {
		//垂直于y轴
		angle = halfPI;
	}
	return angle;
}