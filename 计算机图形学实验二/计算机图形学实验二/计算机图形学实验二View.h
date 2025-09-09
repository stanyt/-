
// 计算机图形学实验二View.h: C计算机图形学实验二View 类的接口
//

#pragma once


class C计算机图形学实验二View : public CView
{
protected: // 仅从序列化创建
	C计算机图形学实验二View() noexcept;
	DECLARE_DYNCREATE(C计算机图形学实验二View)

// 特性
public:
	C计算机图形学实验二Doc* GetDocument() const;
	typedef struct //点
	{
		int x, y;
	} Point;
	typedef struct ENode //边表结点
	{
		int xbot;//直线下端点的x坐标
		int ytop;//直线上端点的y坐标
		double fm;//斜率倒数
		struct ENode* next;//连接下一条边
	} EdgeNode, * pEdgeNode;

	typedef struct //边表定义
	{
		pEdgeNode* base; //表头数组基地址
		int ymin; //y=ymin为最下面一条扫描线
		int size; //表头数组长度，取决于ymax
	}EdgeTable;
	typedef struct aeNode {//活动边结点
		int ytop;//与当前扫描线yi相交的边界边的上端点的y坐标
		double xi;//当前扫描线yi与边界边的交点的x坐标
		double fm;//直线斜率倒数
		struct aeNode* next;//连接下一个边
	} AENode, * pAENode;

	typedef struct P//像素点
	{
		int x, y;
		P* next;
	} PIXEL,*PPIXEL;

	EdgeTable m_ET;
	pAENode m_top=NULL;
	PIXEL* m_pixels = NULL;
	Point* points = NULL;
	int Pnts=0;
	void SortAET(pAENode& top);
	// 操作
public:
	int initET(EdgeTable& ET); //成功返回1，失败返回0
	int createET(Point* points, int nPnts, EdgeTable& ET);// points存储顶点序列，nPnts为顶点数
	int initAET(EdgeTable* ET, pAENode& top); //成功返回1，失败返回0
												 //top为活动边表（定义为带头结点的单链表）的头指针
												 //为活动边表的头结点分配空间，让top指向头结点，将边表最下面的单链表中的结点一一插入到活动边表中。注意，边表结点和活动边表结点的定义不完全一致，要重新组织数据。
	int polygonFill(EdgeTable* ET, pAENode top, PPIXEL& pixels); //pixeles可以定义为一个顺序表，可以利用数据结构里面的代码

	int updateAET(EdgeTable* ET, pAENode& top, int yi); //剔除与当前扫描线yi不相交的边，加入与yi相交的边

	void drawPolyFilled(CDC* pDC, PPIXEL pixels/*存储像素点的链表*/, COLORREF color);

	void ResetAllData();

// 重写
public:
	virtual void OnDraw(CDC* pDC);  // 重写以绘制该视图
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
protected:
	virtual BOOL OnPreparePrinting(CPrintInfo* pInfo);
	virtual void OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnEndPrinting(CDC* pDC, CPrintInfo* pInfo);

// 实现
public:
	virtual ~C计算机图形学实验二View();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

// 生成的消息映射函数
protected:
	DECLARE_MESSAGE_MAP()
public:
//	afx_msg void OnActivate(UINT nState, CWnd* pWndOther, BOOL bMinimized);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
};

#ifndef _DEBUG  // 计算机图形学实验二View.cpp 中的调试版本
inline C计算机图形学实验二Doc* C计算机图形学实验二View::GetDocument() const
   { return reinterpret_cast<C计算机图形学实验二Doc*>(m_pDocument); }
#endif

