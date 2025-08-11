/*******************************************************************************
*                                                                              *
* Author    :  Angus Johnson                                                   *
* Version   :  6.4.2                                                           *
* Date      :  27 February 2017                                                *
* Website   :  http://www.angusj.com                                           *
* Copyright :  Angus Johnson 2010-2017                                         *
*                                                                              *
* License:                                                                     *
* Use, modification & distribution is subject to Boost Software License Ver 1. *
* http://www.boost.org/LICENSE_1_0.txt                                         *
*                                                                              *
* Attributions:                                                                *
* The code in this library is an extension of Bala Vatti's clipping algorithm: *
* "A generic solution to polygon clipping"                                     *
* Communications of the ACM, Vol 35, Issue 7 (July 1992) pp 56-63.             *
* http://portal.acm.org/citation.cfm?id=129906                                 *
*                                                                              *
* Computer graphics and geometric modeling: implementation and algorithms      *
* By Max K. Agoston                                                            *
* Springer; 1 edition (January 4, 2005)                                        *
* http://books.google.com/books?q=vatti+clipping+agoston                       *
*                                                                              *
* See also:                                                                    *
* "Polygon Offsetting by Computing Winding Numbers"                            *
* Paper no. DETC2005-85513 pp. 565-575                                         *
* ASME 2005 International Design Engineering Technical Conferences             *
* and Computers and Information in Engineering Conference (IDETC/CIE2005)      *
* September 24-28, 2005 , Long Beach, California, USA                          *
* http://www.me.berkeley.edu/~mcmains/pubs/DAC05OffsetPolygon.pdf              *
*                                                                              *
*******************************************************************************/
/*术语解析：
   1）裁剪(Clipping)：通常是指在二维平面把一个图形在指定的矩形框以外的部分去除掉。
                 在更广义的角度，指定的裁剪范围不一定是一个矩形，可以是各种各样的多边形，甚至是多个多边形；
				 同样的，我们一般裁剪指的是形态学上的“求交”。
				 在Clipper库中裁剪可以实现4中布尔运算(求交、求和、求异、求异或)；
   2）路径(Path)：是指一系列的有序的点的集合，用来定义一个轮廓(Contour)，
                  这个轮廓既可以是代指一条线/开放路径(line/open path)，也可以代指一个多边形/闭合轮廓(polygon/ closed path)
   3）线(Line)：与Polyline同义，代指一个具有两个点或以上点的开放路径
   4）轮廓(Contour)：与路径同义
   5）孔洞/内轮廓(Hole)：代指一个多边形内部表示该部分不属于该多边形的闭合区域：
                 一个“内轮廓(Hole Polygon)”就是一个代指孔的外围点集的封闭路径。
   6）多边形填充规则(Polygon Filling Rule)：即在一系列的闭合路径中，来定义哪些属于“内部”，哪些属于“外部”
*/
#ifndef clipper_hpp
#define clipper_hpp
#define CLIPPER_VERSION "6.4.2"


/*use_int32：当启用32位精度，效率提升，但是使用范围缩小
  use_xyz：添加一个Z位数据，对性能影响很小
  use_lines：启用开放路径的裁剪；如果该功能关闭(默认开启)，大约有一个小于5%的性能的提升
  use_deprecated：确保代码与6.0版本以前的内容相兼容；该功能未来可能会删除*/

//use_int32: When enabled 32bit ints are used instead of 64bit ints. This
//improve performance but coordinate values are limited to the range +/- 46340
//#define use_int32

//use_xyz: adds a Z member to IntPoint. Adds a minor cost to perfomance.
//#define use_xyz

//use_lines: Enables line clipping. Adds a very minor cost to performance.
#define use_lines
  
//use_deprecated: Enables temporary support for the obsolete functions
//#define use_deprecated  

#include <vector>
#include <list>
#include <set>
#include <stdexcept>
#include <cstring>
#include <cstdlib>
#include <ostream>
#include <functional>
#include <queue>

namespace ClipperLib {


//【1】枚举：ClipType、PolyType、PolyFillType
/*ClipType:
    交集、合并、求差、异或
*/
/*PolyType:
　　多边形的布尔运算类型主要来设置两组多边形的属性，来分别代表被裁剪(subject)和裁剪(clip)的多边形。
    无论何时路径组(Paths)被添加到Clipper对象中，它们都应该被指定类型到底是subject还是clip。
　　求和运算(UNION)可以在单个路径组或两个路径组当中，但是所有其他的布尔运算需要设定两个路径组的类型获取有意义的结果。
*/
/*PolyFillType:
    多边形填充策略。
*/
enum ClipType { ctIntersection, ctUnion, ctDifference, ctXor };
enum PolyType { ptSubject, ptClip };
//By far the most widely used winding rules for polygon filling are
//到目前为止最广泛使用的多边形描述规则为:
//EvenOdd & NonZero (GDI, GDI+, XLib, OpenGL, Cairo, AGG, Quartz, SVG, Gr32)
//Others rules include Positive, Negative and ABS_GTR_EQ_TWO (only in OpenGL)
//see http://glprogramming.com/red/chapter11.html
enum PolyFillType { pftEvenOdd, pftNonZero, pftPositive, pftNegative };
//------------------------------------------------------------------------------









//【2】结构体IntPoint
/*cInt:
     是Clipper库用来表示点坐标数据使用的，目前Clipper库使用整形数据代替浮点数据来保证数据的鲁棒性。
　   默认的cInt代表了一个有符号64位整形数据并且整个多边形的坐标范围可以达到±9.2e+18的范围内。
	 这容纳了整个浮点数坐标可以使其精度得到最完整的保留。
	 但是，如果坐标范围可以被控制在 ± 3.0e+9之内，那么通过避免了大数的运算，可以得到大约百分之十的效率提升。
	 如果预编译器定义了use_int32，则效率可以更高。*/
#ifdef use_int32
  typedef int cInt;
  static cInt const loRange = 0x7FFF;
  static cInt const hiRange = 0x7FFF;
#else
  typedef signed long long cInt;
  static cInt const loRange = 0x3FFFFFFF;
  static cInt const hiRange = 0x3FFFFFFFFFFFFFFFLL;
  typedef signed long long long64;     //used by Int128 class
  typedef unsigned long long ulong64;

#endif
 //
/* IntPoint:
    整形点数据结构用来代表Clipper库中相关的所有点,Clipper库刻意选择了整形存储类型类保证数值稳定。
　　一系列的IntPoint被保存在Path结构中，构成了一个轮廓。
　　在版本6.0以上，IntPoint现在可以拥有第三个成员“Z”，这可以通过预编译器中定义“use_xyz”来实现，当Z轴数据也被加入时，它的值也会被考虑进裁剪的行为中去，但是，在那些没有对应的Z值交点处，该值会被设定为0，除非用户提供了回调函数。
　　用户如果希望使用浮点数进行Clip，那么必须手动的进行正确的对浮点数进行缩放为IntPoint，在使用Clipper进行处理。*/
struct IntPoint {
  cInt X;
  cInt Y;
#ifdef use_xyz
  cInt Z;
  IntPoint(cInt x = 0, cInt y = 0, cInt z = 0): X(x), Y(y), Z(z) {};
#else
  IntPoint(cInt x = 0, cInt y = 0): X(x), Y(y) {};
#endif

  friend inline bool operator== (const IntPoint& a, const IntPoint& b)
  {
    return a.X == b.X && a.Y == b.Y;
  }
  friend inline bool operator!= (const IntPoint& a, const IntPoint& b)
  {
    return a.X != b.X  || a.Y != b.Y; 
  }
};
//------------------------------------------------------------------------------







//【3】结构体DoublePoint
/*Path:
   这个结构包含一系列的整形数据点来定义一个单独的轮廓；
   路径由两个及以上的点数据组成，并且可以是开放的，当它闭合的时候也可以代表多边形(Polygon)；
   路径的开放与否是由其内容决定的，封闭的路径可能是“外轮廓”或“内轮廓(内孔)”，这主要由其方向(顺时针或者逆时针)决定的
　 多个路径可以添加进Paths结构体组成一组路径。
*/
/*Paths:
   由多个Path组成的基本类型；
　 可以包含开轮廓或者闭合轮廓；
*/
typedef std::vector< IntPoint > Path;
typedef std::vector< Path > Paths;
inline Path& operator <<(Path& poly, const IntPoint& p) {poly.push_back(p); return poly;}
inline Paths& operator <<(Paths& polys, const Path& p) {polys.push_back(p); return polys;}
std::ostream& operator <<(std::ostream &s, const IntPoint &p);
std::ostream& operator <<(std::ostream &s, const Path &p);
std::ostream& operator <<(std::ostream &s, const Paths &p);
//
struct DoublePoint
{
  double X;
  double Y;
  DoublePoint(double x = 0, double y = 0) : X(x), Y(y) {}
  DoublePoint(IntPoint ip) : X((double)ip.X), Y((double)ip.Y) {}
};
//------------------------------------------------------------------------------







//【4】PolyNode类
/*PolyNode类:
   PolyNodes是被封装在PolyTree的容器中，同时提供了一个数据结构来代表由Excute()方法返回的多边形轮廓中的父子关系。
　 一个PolyNode对象代表一个多边形；它的“IsHole”属性表明它是一个“外轮廓”还是一个“内孔”，
   PolyNodes可能包含任意数量的PolyNode子对象，一般为外轮廓的子对象是内轮廓，而内轮廓的子对象是(嵌套的)外轮廓；
*/
#ifdef use_xyz
typedef void (*ZFillCallback)(IntPoint& e1bot, IntPoint& e1top, IntPoint& e2bot, IntPoint& e2top, IntPoint& pt);
#endif
enum InitOptions {ioReverseSolution = 1, ioStrictlySimple = 2, ioPreserveCollinear = 4};
/*JoinType:
    1)jtMiter：对于斜接式交点来说，有必要设定一个阀值，因为偏置的轮廓在极其窄的相交点处可能会造成“尖角”。为了将这些潜在的尖角包含在内，ClippperOffset对象的MiterLimit属性用来制定一个偏置点所能容忍的最大值；对于所有给定的边缘交点处，一旦斜接式交点超过了该阀值，那么方形交角将会被应用；
	2)jtRound：当扁平的路径始终无法完美的获取角度信息，他们等价于一系列的圆弧曲线(可以查阅ClipperObject和ArcTolerance属性)
	3)jtSquare：相当于斜接式当中的delta值始终为1的情况；
*/
enum JoinType {jtSquare, jtRound, jtMiter};
/*关于EndType(结束类型)总共有五种值：
    1)etClosedPolygon：末点是相交的，并且使用了JoinType来使路径视作一个多边形填充；
	2)etClosedLine：末点是相交的，并且使用了JoinType来使路径视作一条线进行填充；
	3)etOpenSqure：末点使用方形尾和扩展的delta角度；
	4)etOpenRound：末点使用圆形尾和扩展的delta角度；
	5)etOpenButt：末点使用了方向尾，没有任何扩展；
　　注意：在etClosedPolygon和etClosedLine类型中，无论首末点是否重合，路径结束的情况将会相同。
   (主要针对部分图形格式，规定首末点相同，这里Clipper统一采用了非首末点相同的情况)
*/
enum EndType { etClosedPolygon, etClosedLine, etOpenButt, etOpenSquare, etOpenRound };
class PolyNode;
typedef std::vector< PolyNode* > PolyNodes;

//PolyNode类
class PolyNode 
{ 
public:
    PolyNode();
    virtual ~PolyNode(){};
	/*Contour:
	 	返回该路径的一系列(List)点集坐标；*/
    Path Contour;
    PolyNodes Childs;
	/*Parent:
	    返回父节点；
        对于PolyTree对象(同样是一个PolyNode)来说没有父对象，将会返回一个空指针；*/
    PolyNode* Parent;
	/*GetNext():
     	该方法返回的PolyNode将会是第一个子对象，然后依次是下一个对象，否则是下一个对象；
        一个PolyTree可以很方便的被遍历，通过使用GetFIrst()，然后接下来使用GetNext()知道最终返回一个空指针；*/
    PolyNode* GetNext() const;
	/*IsHole():
　　 	当该PolyNode为孔洞时，返回True；
　　 	外轮廓的子对象永远是孔洞，同时孔洞的子对象永远是(被嵌套)外轮廓；
　　 	对于PolyNode来说没有定义IsHole属性，但是其最高层的子对象永远都是外轮廓；*/
    bool IsHole() const;
	/*IsOpen():
	 	当该轮廓为开放路径时该属性为True，只有最高级的PolyNode才可以包含开放轮廓；
	*/
    bool IsOpen() const;
	/*ChildCount():
	    返回一个PolyNode所有子对象数量;
	*/
    int ChildCount() const;
private:
    //PolyNode& operator =(PolyNode& other); 
    unsigned Index; //node index in Parent.Childs
    bool m_IsOpen;
    JoinType m_jointype;
    EndType m_endtype;
    PolyNode* GetNextSiblingUp() const;
    void AddChild(PolyNode& child);
    friend class Clipper; //to access Index
    friend class ClipperOffset; 
};






//【5】PolyTree类
/*PolyTree类:
    PolyTree被设计成一个只读数据结构，只能用来接收裁剪或者偏置的结果。
	一般在结果中经常会选择是否使用Paths或者PolyTree来获取最终的结果；
	PolyTree数据结构优于Paths，能够正确反应返回类型的*父子关系*，能够对开放路径和闭合轮廓进行区别。
	也正因为PolyTree有着比Paths更复杂的结构，导致算法效率下降大约5%以上，
	PolyTree目前只能用于寻找父子关系或开放路径需要考虑的场合；
　　在Clipper.Execute和ClipperOffset.Execute两个函数中，可以使用一个空的PolyTree对象来作为接收solution参数接收结果，
    一旦裁剪工作和偏置工作完成后，函数就会将结果已PolyTree的形式返回出来；
　　一个PolyTree对象可以包含任何数目的PolyNode子对象，其中每一个PolyNode代表了多边形的一个轮廓(内轮廓或者外轮廓)。
    PolyTree本身就是一个特殊的PolyNode对象，它的子对象即代表结果中了最高级别的外轮廓，
	而它自身的Contour数据始终为空，被包含的最高级别的PolyNode还可能包含它自己的子对象(内孔)，
	甚至自己的内孔还可以包括被嵌套的外轮廓等。但是外轮廓的子对象永远是孔，孔的子对象永远是外轮廓。
　　PolyTree可以包含开放路径。开放路径永远会在最高级别的子轮廓中存储，
    提供了两个函数可以快速的分离提取PolyTree开放路径和封闭轮廓---OpenPathsFromPolyTree和ClosedPathsFromPolyTree。
*/
class PolyTree: public PolyNode
{ 
public:
    ~PolyTree(){ Clear(); };
	/*GetFirst():
	   该方法返回第一个有效的polygon的PolyNode的指针，否则返回空；
	*/
    PolyNode* GetFirst() const;
	/*Clear():
	   该方法将删除PolyTree对象中所有的子对象。
　　   Clear一般不需要显式调用，每次执行Clipper.Execute方法每次接受一个PolyTree参数，
	   并在生成新的结果之前会自动清除其中的内容。
	   同样的，PolyTree的析构函数会自动清理其内部包含的PolyNode。
	*/
    void Clear();
	/*Total():
	   返回该PolyTree所包含的所有PolyNodes的数量，该值不应和ChildCount混淆，
	   后者是返回当前PolyNode所包含的下一层子轮廓数量。
	*/
    int Total() const;
private:
  //PolyTree& operator =(PolyTree& other);
  PolyNodes AllNodes;
    friend class Clipper; //to access AllNodes
};









//【6】Clipper相关的一些函数及数据结构声明
/*Orientation():
　　方向只有在封闭的曲线里面是重要的，方向的定义就是在给定的封闭曲线中给出点集是按照顺时针还是逆时针进行排列；
    方向同样和轴的方向有关联：
	在Y轴向上显示的模式中，方向变量为true对应的是逆时针轮廓；
    在Y轴向下显示模式中，方向变量为true对应的是顺时针轮廓；
  注意：
    自交多边形有着不确定的方向性，此时函数不会返回一个有意义的值；
	大部分2D图形显示库(例如GDI、GDI+)甚至SVG文件格式有其坐标原点(在左上角，Y轴向下)。但是，一部分显示库(OpenGL等)，可以自定义坐标原点，或者自定义Y方向朝上；
	对于Non-Zero填充的多边形，内环(内孔) 的方向必须与外环相反；
    对于由Clipper库的Execute方法，他们的外孔结果永远为true，内孔结果永远为false；(除非ReverseSolution属性已经被启用) */
bool Orientation(const Path &poly);
/*Area():
    该函数返回多边形的面积(默认输入的多边形为封闭轮廓)。
	根据方向的不同，该值大小可能为正或负。如果方向为正，则结果为正；如果方向为负，则结果为负；*/
double Area(const Path &poly);
/*PointInPolygon():
　　判断点是否在多边形内，如果返回0则是不在，-1则在多边形边缘上，1在多边形内；*/
int PointInPolygon(const IntPoint &pt, const Path &path);
/*SimplifyPolygon()
　　将自交部分从自身的部分剔除(通过指定一个FillType来实现一个布尔求和操作)
　　多个没有相邻重复点(或者说没有"接触")的多边形将会被分割为两个多边形组；*/
void SimplifyPolygon(const Path &in_poly, Paths &out_polys, PolyFillType fillType = pftEvenOdd);
void SimplifyPolygons(const Paths &in_polys, Paths &out_polys, PolyFillType fillType = pftEvenOdd);
void SimplifyPolygons(Paths &polys, PolyFillType fillType = pftEvenOdd);

/*CleanPolygon():
    主要用来移除以下类型的点集：
	 1)连接点共线的边，或者近似共线的边(那么在指定距离内不会存在共线点)；
	 2)距离过近的相邻点(在指定范围内)；
	 3)在次相邻的线段以及无关线段之间距离过小(在指定范围之内)；次相邻是指两个点之间还有一个点(无关点)；

	函数中的distance默认值为√2，所有轮廓上每个点如果在X或者Y方向上与相邻点或者次相邻点之间的距离小于1个单位的点将会被去除。(如果相邻边无关点次相邻也会被移除)
    C++限定：该函数被重载，在第一种定义中，in_poly和out_poly可以指同一个路径，来防止进入到第二种重载就自动清楚Path中的内*/
void CleanPolygon(const Path& in_poly, Path& out_poly, double distance = 1.415);
void CleanPolygon(Path& poly, double distance = 1.415);
void CleanPolygons(const Paths& in_polys, Paths& out_polys, double distance = 1.415);
void CleanPolygons(Paths& polys, double distance = 1.415);

/*MinkowskiDiff():
　　闵可夫斯基差，用来检测多边形碰撞使用
  MinkowskiSum():
  　闵可夫斯基和*/
void MinkowskiSum(const Path& pattern, const Path& path, Paths& solution, bool pathIsClosed);
void MinkowskiSum(const Path& pattern, const Paths& paths, Paths& solution, bool pathIsClosed);
void MinkowskiDiff(const Path& poly1, const Path& poly2, Paths& solution);
/*PolyTreeToPaths():
　　将PolyTree类型数据转换为Paths数据*/
void PolyTreeToPaths(const PolyTree& polytree, Paths& paths);
/*ClosedPathsFromPolyTree():
    从PolyTree中提取闭合轮廓部分*/
void ClosedPathsFromPolyTree(const PolyTree& polytree, Paths& paths);
/*OpenPathsFromPolyTree():
　　从PolyTree中提取开放路径部分*/
void OpenPathsFromPolyTree(PolyTree& polytree, Paths& paths);
/*ReversePath():
　　将点集组进行倒序排列*/
void ReversePath(Path& p);
void ReversePaths(Paths& p);
/*IntRect():
　　用于接受Clipper库的GetBounds()函数的结果(包围盒)；*/
struct IntRect { cInt left; cInt top; cInt right; cInt bottom; };

//内部使用的枚举
enum EdgeSide { esLeft = 1, esRight = 2};

//forward declarations (for stuff used internally) ...
//内部使用的声明
struct TEdge;
struct IntersectNode;
struct LocalMinimum;
struct OutPt;
struct OutRec;
struct Join;

typedef std::vector < OutRec* > PolyOutList;
typedef std::vector < TEdge* > EdgeList;
typedef std::vector < Join* > JoinList;
typedef std::vector < IntersectNode* > IntersectList;
//------------------------------------------------------------------------------








//【7】ClipperBase类：Clipper类的基类
//ClipperBase is the ancestor to the Clipper class. It should not be
//instantiated directly. This class simply abstracts the conversion of sets of
//polygon coordinates into edge objects that are stored in a LocalMinima list.
///ClipperBase是Clipper类的基类。
//它不应该被直接/实例化。这个类简单地将多边形坐标集合的转换为存储在LocalMinima列表中的边缘对象。
class ClipperBase
{
public:
  ClipperBase();
  virtual ~ClipperBase();
  /*AddPath():
      任何数量的实体路径和剪切路径都可以被添加到一个AddPath()方法中去，或者通过AddPaths()来实现添加到一个组中去，或者两者混用；
  　　实体路径可以是开线段集或者是闭合线段，但是裁剪线段必须是闭合的；
	  在闭合的路径中，方向问题应当结合filling rule来进行考虑，并且是通过Clipper库当中的Execute()方法来传递的；
	  路径的坐标范围：类似前中文的IntPoint范围；
	  返回值内容：如果输入的路径不正确，该函数会返回false；在以下情况路径会被视为不正确：
	    1)该路径少于两个点；
		2)有两个点但是不是一个开放路径；
		3)点集全部是共线的但是不是一个开放路径；
  */
  virtual bool AddPath(const Path &pg, PolyType PolyTyp, bool Closed);
  bool AddPaths(const Paths &ppg, PolyType PolyTyp, bool Closed);
  /*Clear():
      去除了Clipper对象中所有存在的被裁剪对象和裁剪对象，使得该Clipper对象可以重用。
  */
  virtual void Clear();
  /*GetBounds():
      返回Clipper对象中包含的所有多边形的最小包围矩形(该矩形长和高和坐标轴平行)。
  */
  IntRect GetBounds();
  /*m_PreserveCollinear:
     默认的，当输入被裁剪和裁剪多边形的内容中三个或者更多的点是共线的，
	 Clipper对象会在进行布尔运算之前对多余的共线点进行删除；
	 当设定PreserveColinear属性防止了这种行为，来允许共线的点的情况出现在结果当中；
  */
  bool PreserveCollinear() {return m_PreserveCollinear;};
  void PreserveCollinear(bool value) {m_PreserveCollinear = value;};
protected:
  void DisposeLocalMinimaList();
  TEdge* AddBoundsToLML(TEdge *e, bool IsClosed);
  virtual void Reset();
  TEdge* ProcessBound(TEdge* E, bool IsClockwise);
  void InsertScanbeam(const cInt Y);
  bool PopScanbeam(cInt &Y);
  bool LocalMinimaPending();
  bool PopLocalMinima(cInt Y, const LocalMinimum *&locMin);
  OutRec* CreateOutRec();
  void DisposeAllOutRecs();
  void DisposeOutRec(PolyOutList::size_type index);
  void SwapPositionsInAEL(TEdge *edge1, TEdge *edge2);
  void DeleteFromAEL(TEdge *e);
  void UpdateEdgeIntoAEL(TEdge *&e);

  typedef std::vector<LocalMinimum> MinimaList;
  MinimaList::iterator m_CurrentLM;
  MinimaList           m_MinimaList;

  bool              m_UseFullRange;
  EdgeList          m_edges;
  bool              m_PreserveCollinear;
  bool              m_HasOpenPaths;
  PolyOutList       m_PolyOuts;
  TEdge           *m_ActiveEdges;

  typedef std::priority_queue<cInt> ScanbeamList;
  ScanbeamList     m_Scanbeam;
};
//------------------------------------------------------------------------------








//【8】Clipper类
/*Clipper类:
    Clipper类将布尔运算内容(包含交并否异或)进行封装，称之为多边形裁剪；
　　输入的多边形，不管是subject还是clip，都通过AddPath或者AddPaths方法传递给Clipper对象，
    最后使用Execute函数进行裁剪，多个布尔运算可以通过输入相同的多边形，然后反复执行Execute函数来实现；
*/
class Clipper : public virtual ClipperBase
{
public:
  Clipper(int initOptions = 0);
  bool Execute(ClipType clipType,
      Paths &solution,
      PolyFillType fillType = pftEvenOdd);
  bool Execute(ClipType clipType,
      Paths &solution,
      PolyFillType subjFillType,
      PolyFillType clipFillType);
  bool Execute(ClipType clipType,
      PolyTree &polytree,
      PolyFillType fillType = pftEvenOdd);
  bool Execute(ClipType clipType,
      PolyTree &polytree,
      PolyFillType subjFillType,
      PolyFillType clipFillType);
  /*ReverseSolution():
      当这个属性被设定为true时，由Execute方法返回的函数将会与其正常方向相反；
  */
  bool ReverseSolution() { return m_ReverseOutput; };
  void ReverseSolution(bool value) {m_ReverseOutput = value;};
  /*m_StrictSimple:
       一个简单多边形是指没有自交现象的多边形；
       一个弱简单的多边形是指一个简单多边形包含重合点以及重合的线段；
	   一个强简单多边形是指一个简单多边形不包含重合点以及重合的线段；
	   对于点“重合”的定义是指如果多边形内的两个以上的点具有相同的坐标(并在序列上来说不是相邻点，即相邻点除外)。
	   一条边接触到另一条边的定义是指这条边的一个端点与接触到另一条边(相邻边除外)相接触，或者他们是共线或覆盖关系(包括相邻边)。
	   由Clipper库的裁剪操作返回的多边形都是简单多边形，当StrictlySimple属性被启用，返回的多边形将会是是强简单多边形，否则会返回弱简单多边形。算法因为计算强简单多边形太大，导致该选项是默认关闭的。
  */
  bool StrictlySimple() {return m_StrictSimple;};
  void StrictlySimple(bool value) {m_StrictSimple = value;};
  //set the callback function for z value filling on intersections (otherwise Z is 0)
#ifdef use_xyz
  void ZFillFunction(ZFillCallback zFillFunc);
#endif
protected:
  virtual bool ExecuteInternal();
private:
  JoinList         m_Joins;
  JoinList         m_GhostJoins;
  IntersectList    m_IntersectList;
  ClipType         m_ClipType;
  typedef std::list<cInt> MaximaList;
  MaximaList       m_Maxima;
  TEdge           *m_SortedEdges;
  bool             m_ExecuteLocked;
  PolyFillType     m_ClipFillType;
  PolyFillType     m_SubjFillType;
  bool             m_ReverseOutput;
  bool             m_UsingPolyTree; 
  bool             m_StrictSimple;
#ifdef use_xyz
  ZFillCallback   m_ZFill; //custom callback 
#endif
  void SetWindingCount(TEdge& edge);
  bool IsEvenOddFillType(const TEdge& edge) const;
  bool IsEvenOddAltFillType(const TEdge& edge) const;
  void InsertLocalMinimaIntoAEL(const cInt botY);
  void InsertEdgeIntoAEL(TEdge *edge, TEdge* startEdge);
  void AddEdgeToSEL(TEdge *edge);
  bool PopEdgeFromSEL(TEdge *&edge);
  void CopyAELToSEL();
  void DeleteFromSEL(TEdge *e);
  void SwapPositionsInSEL(TEdge *edge1, TEdge *edge2);
  bool IsContributing(const TEdge& edge) const;
  bool IsTopHorz(const cInt XPos);
  void DoMaxima(TEdge *e);
  void ProcessHorizontals();
  void ProcessHorizontal(TEdge *horzEdge);
  void AddLocalMaxPoly(TEdge *e1, TEdge *e2, const IntPoint &pt);
  OutPt* AddLocalMinPoly(TEdge *e1, TEdge *e2, const IntPoint &pt);
  OutRec* GetOutRec(int idx);
  void AppendPolygon(TEdge *e1, TEdge *e2);
  void IntersectEdges(TEdge *e1, TEdge *e2, IntPoint &pt);
  OutPt* AddOutPt(TEdge *e, const IntPoint &pt);
  OutPt* GetLastOutPt(TEdge *e);
  bool ProcessIntersections(const cInt topY);
  void BuildIntersectList(const cInt topY);
  void ProcessIntersectList();
  void ProcessEdgesAtTopOfScanbeam(const cInt topY);
  void BuildResult(Paths& polys);
  void BuildResult2(PolyTree& polytree);
  void SetHoleState(TEdge *e, OutRec *outrec);
  void DisposeIntersectNodes();
  bool FixupIntersectionOrder();
  void FixupOutPolygon(OutRec &outrec);
  void FixupOutPolyline(OutRec &outrec);
  bool IsHole(TEdge *e);
  bool FindOwnerFromSplitRecs(OutRec &outRec, OutRec *&currOrfl);
  void FixHoleLinkage(OutRec &outrec);
  void AddJoin(OutPt *op1, OutPt *op2, const IntPoint offPt);
  void ClearJoins();
  void ClearGhostJoins();
  void AddGhostJoin(OutPt *op, const IntPoint offPt);
  bool JoinPoints(Join *j, OutRec* outRec1, OutRec* outRec2);
  void JoinCommonEdges();
  void DoSimplePolygons();
  void FixupFirstLefts1(OutRec* OldOutRec, OutRec* NewOutRec);
  void FixupFirstLefts2(OutRec* InnerOutRec, OutRec* OuterOutRec);
  void FixupFirstLefts3(OutRec* OldOutRec, OutRec* NewOutRec);
#ifdef use_xyz
  void SetZ(IntPoint& pt, TEdge& e1, TEdge& e2);
#endif
};
//------------------------------------------------------------------------------










//【9】ClipperOffset类
class ClipperOffset 
{
public:
  /*构造函数：
	构造函数包含了两个可选参数，MiterLimit和ArcTolerance，这两个参数和其同名的属性的含义是相同的。
	MiterLimit只是在JoinType是jtMiter的时候才启用，
	ArcTolerance只有在JoinType是jtRound或者当EndType是开放式轮廓的时候才有效；
  */
  ClipperOffset(double miterLimit = 2.0, double roundPrecision = 0.25);
  ~ClipperOffset();
  /*AddPath():
     向ClipperOffset对象添加一个路径用来准备偏置,其中开放式路径只能被偏移一个正值；
  */
  void AddPath(const Path& path, JoinType joinType, EndType endType);
  void AddPaths(const Paths& paths, JoinType joinType, EndType endType);
  /*Execute():
  　　该方法有两个参数:
	  第一个是接受结果的结构(可以是PolyTree或Paths中的一种)，
	  第二个参数是指偏移量的大小--*负值会缩水，正值会膨胀*
	　该方法可以被调用多次，来实现对相同路径实现不同程度的偏置
  */
  void Execute(Paths& solution, double delta);
  void Execute(PolyTree& solution, double delta);
  /*Clear():
      清空所有多边形对象;
  */
  void Clear();
  double MiterLimit;
  double ArcTolerance;
private:
  Paths m_destPolys;
  Path m_srcPoly;
  Path m_destPoly;
  std::vector<DoublePoint> m_normals;
  double m_delta, m_sinA, m_sin, m_cos;
  /*MiterLimit:
     该属性包含了一个比例系数(=最大容忍距离/偏置距离)，当大于最大容忍距离时，则会使用1*delta距离来进行；
  　 默认的MiterLimit值大小是2*，这也是允许的最小MiterLimit大小，如果没有规定合理的MiterLimit，在部分尖锐的拐角处就会形成长的突起。
  */
  double m_miterLim, m_StepsPerRad;
  IntPoint m_lowest;
  PolyNode m_polyNodes;

  void FixOrientations();
  void DoOffset(double delta);
  void OffsetPoint(int j, int& k, JoinType jointype);
  void DoSquare(int j, int k);
  void DoMiter(int j, int k, double r);
  void DoRound(int j, int k);
};
//------------------------------------------------------------------------------










//【10】clipperException类
class clipperException : public std::exception
{
  public:
    clipperException(const char* description): m_descr(description) {}
    virtual ~clipperException() throw() {}
    virtual const char* what() const throw() {return m_descr.c_str();}
  private:
    std::string m_descr;
};
//------------------------------------------------------------------------------

} //ClipperLib namespace

#endif //clipper_hpp


