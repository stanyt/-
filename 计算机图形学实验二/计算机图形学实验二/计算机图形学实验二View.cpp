
// 计算机图形学实验二View.cpp: C计算机图形学实验二View 类的实现
//

#include "pch.h"
#include "framework.h"
// SHARED_HANDLERS 可以在实现预览、缩略图和搜索筛选器句柄的
// ATL 项目中进行定义，并允许与该项目共享文档代码。
#ifndef SHARED_HANDLERS
#include "计算机图形学实验二.h"
#endif

#include "计算机图形学实验二Doc.h"
#include "计算机图形学实验二View.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif
#define ARRNUM 1000
char DEBUG[10];
// C计算机图形学实验二View

IMPLEMENT_DYNCREATE(C计算机图形学实验二View, CView)

BEGIN_MESSAGE_MAP(C计算机图形学实验二View, CView)
	// 标准打印命令
	ON_COMMAND(ID_FILE_PRINT, &CView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_DIRECT, &CView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_PREVIEW, &CView::OnFilePrintPreview)
//	ON_WM_ACTIVATE()
ON_WM_LBUTTONDOWN()
ON_WM_RBUTTONDOWN()
END_MESSAGE_MAP()

// C计算机图形学实验二View 构造/析构

C计算机图形学实验二View::C计算机图形学实验二View() noexcept
{
	// TODO: 在此处添加构造代码

}

C计算机图形学实验二View::~C计算机图形学实验二View()
{
}

BOOL C计算机图形学实验二View::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: 在此处通过修改
	//  CREATESTRUCT cs 来修改窗口类或样式

	return CView::PreCreateWindow(cs);
}
int C计算机图形学实验二View::initET(EdgeTable& ET)
{
	ET.base = new pEdgeNode[ARRNUM]();

	if (ET.base == NULL) {
		return 0;
	}
	for (int i = 0; i < ARRNUM; ++i) {
		ET.base[i] = NULL;//判断是否填入了边

	}
	return 1;
}

int C计算机图形学实验二View::createET(Point* points, int nPnts, EdgeTable& ET)
{
	ET.size = nPnts - 1;
	double xtop;
	int ymin;
	pEdgeNode* p = new pEdgeNode[ARRNUM];//临时Prev指针
	pEdgeNode cur;
	if (!p) return 0;
	//为边存入顶点序列
	int i;
	for (i = 0; i < nPnts - 1; ++i) {
		ymin = points[i].y < points[i + 1].y ? points[i].y : points[i + 1].y;

		cur = new EdgeNode();
		if (!cur) return 0;
		cur->xbot = points[i].y < points[i + 1].y ? points[i].x : points[i + 1].x;
		cur->ytop = points[i].y > points[i + 1].y ? points[i].y : points[i + 1].y;
		xtop = points[i].y > points[i + 1].y ? points[i].x : points[i + 1].x;
		cur->fm = (xtop - cur->xbot) / (double)(cur->ytop - ymin);
		if (ET.base[ymin] == NULL) {//存入边表基边
			ET.base[ymin] = cur;
		}
		else {
			p[ymin]->next = cur;
		}
		p[ymin] = cur;
		cur->next = NULL;
	}
	i = nPnts - 1;
	ymin = points[i].y < points[0].y ? points[i].y : points[0].y;
	cur = new EdgeNode();
	cur->xbot = points[i].y < points[0].y ? points[i].x : points[0].x;
	cur->ytop = points[i].y > points[0].y ? points[i].y : points[0].y;
	xtop = points[i].y > points[0].y ? points[i].x : points[0].x;
	cur->fm = (xtop - cur->xbot) /(double) (cur->ytop - ymin);
	if (ET.base[ymin] == NULL) {//存入边表基边
		ET.base[ymin] = cur;
	}
	else {
		p[ymin]->next= cur;
	}
	p[ymin] = cur;
	cur->next = NULL;
	return 1;

	/*for (int i = 0; i < ARRNUM; ++i) {
		if (ET.base[i]) {
			p[i] = ET.base[i];
			while (p[i]) {
				sprintf_s(DEBUG, 10, "%d", ymin);
				AfxMessageBox(CString(DEBUG));//没问题
				p[i] = p[i]->next;
			}
		}

	}*/
	
}
//链表建立错误
int C计算机图形学实验二View::initAET(EdgeTable* ET, pAENode& top)
{
	pAENode p=top,cur=NULL;
	pEdgeNode e;
	for (int i = 0; i < ARRNUM; ++i) {
		if (ET->base[i]) {//活动边表初始化为以ybot为底部y值的边表
			e = ET->base[i];
			while (e) {
				cur = new AENode();
				if (!cur) return 0;
				cur->fm = e->fm;
				cur->xi = e->xbot;
				cur->ytop = e->ytop;
				cur->next=NULL;
				if (top == NULL) {
					top = cur;
				}
				else {
					p->next = cur;
				}p = cur;
				e = e->next;
				//AfxMessageBox(_T("以ymin为底的边"));正常
			}
			ET->ymin = i;
			return 1;
		}		
	}
}
//链表建立错误,xi为double类型
int C计算机图形学实验二View::polygonFill(EdgeTable* ET, pAENode top, PPIXEL& pixels)
{
	int yi=ET->ymin;

	pAENode ae;
	PPIXEL prev = pixels,cur=NULL;
	int num = 0;

	for (; top; updateAET(ET,top, ++yi) ) {
		ae = top;
		while (ae && ae->next) {
			
			//成对填充
			for (double j = ae->xi; j <= ae->next->xi; ++j,++num) {

				cur = new PIXEL();
				if (!cur) return 0;
				cur->x = j;
				cur->y = yi;
				cur->next = NULL;
				if (!prev) {
					pixels = cur;
				}
				else {
					prev->next = cur;
				}
				prev = cur;
			}
			ae = ae->next->next;

			//if (ae && !ae->next) {
				//sprintf_s(DEBUG, 20, "只剩有一条边"); AfxMessageBox(CString(DEBUG));//没问题
			//}
		}

	}

	return num;
}
//链表建立错误
int C计算机图形学实验二View::updateAET(EdgeTable* ET, pAENode& top, int yi)
{	
	pEdgeNode p;
	//删除，更新
	pAENode e = top,a,cur=NULL,prev=NULL;
	while (e&&e->next) {

		if (yi >= e->next->ytop) {
			//删除
			a = e->next;
			e->next = e->next->next;
			delete a;
		}
		else {
			//更新
			e->next->xi += e->next->fm;
		}
		e = e->next;
	}


	if (top && top->ytop <= yi) {
		a = top;
		top = top->next;
		delete a;
	}
	else if(top) {
		top->xi += top->fm;
	}

	//增加交点的xi值
	p=ET->base[yi];
	prev=top;
	while (prev&&prev->next) {
		prev = prev->next;
	}
	while (p) {

		
		cur = new AENode();
		cur->fm = p->fm;
		cur->xi = p->xbot;
		cur->ytop = p->ytop;
		cur->next=NULL;
		if (!prev) {
			top = cur;
			sprintf_s(DEBUG, 20, "只剩有一条边%d", p->ytop);AfxMessageBox(CString(DEBUG));//没问题
		}
		else {
			prev->next = cur;
		}prev = cur;
		p = p->next;

	}
	//TODO：排序活动边表

	SortAET(top);

	return 0;
}
//链表建立错误
void C计算机图形学实验二View::SortAET(pAENode& top) {
	pAENode temp=top, cur=top,prev=top,New=NULL,newList=NULL,newPrev=NULL;
	while (top) {
		temp = top, cur = top, prev = top;
		while (cur->next) {
			if (cur->next->xi < temp->xi) {
				temp = cur->next;
				prev = cur;
			}
			cur = cur->next;
		}
		if (temp == top) {
			top = top->next;
		}
		else {
			prev->next = temp->next;
		}
		//新链表
		temp->next = NULL;
		if (newList == NULL) {
			newList = temp;


		}
		else {
			newPrev->next = temp;
		}
		newPrev = temp;
	}
	top = newList;
	
	/*while (newList) {
		sprintf_s(DEBUG, 30, "%lf", newList->xi);
		newList = newList->next;
	}
	AfxMessageBox(CString(DEBUG));//没问题
*/
}

void C计算机图形学实验二View::drawPolyFilled(CDC* pDC, PPIXEL pixels/*存储像素点的链表*/, COLORREF color)
{
	PPIXEL p = pixels;
	int i = 0;
	while (p) {
		//sprintf_s(DEBUG, 20, "%d,%d", p->x,p->y);
		//AfxMessageBox(CString(DEBUG));//没问题
		pDC->SetPixel(p->x, p->y, color+RGB(++i % 255,i % 255,i+3%255));
		p = p->next;
		
	}
}

// C计算机图形学实验二View 绘图

void C计算机图形学实验二View::OnDraw(CDC* pDC)
{
	C计算机图形学实验二Doc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);
	if (!pDoc)
		return;
	drawPolyFilled(pDC, m_pixels, RGB(34, 0, 156));
	// TODO: 在此处为本机数据添加绘制代码
}



void C计算机图形学实验二View::ResetAllData() {
	delete[]points;
	while (m_pixels) {
		PPIXEL e = m_pixels;
		m_pixels = m_pixels->next;
		delete e;
	}
	pAENode pae = m_top,ae=m_top;
	//while (pae) {
	//	ae = pae;
	//	pae = pae->next;
	//	delete ae;
	//}
	m_top = NULL;
	m_pixels = NULL;
	points = NULL;
	pEdgeNode e,a;
	for(int i=0;i<ARRNUM;++i)
		if (m_ET.base[i]) {
			e = m_ET.base[i];
			m_ET.base[i] = NULL;
			//清除链表
			while (e) {
				a = e;
				e = e->next;
				delete a;
			}
		}
	Pnts = 0;
}


// C计算机图形学实验二View 打印

BOOL C计算机图形学实验二View::OnPreparePrinting(CPrintInfo* pInfo)
{
	// 默认准备
	return DoPreparePrinting(pInfo);
}

void C计算机图形学实验二View::OnBeginPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: 添加额外的打印前进行的初始化过程
}

void C计算机图形学实验二View::OnEndPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: 添加打印后进行的清理过程
}


// C计算机图形学实验二View 诊断

#ifdef _DEBUG
void C计算机图形学实验二View::AssertValid() const
{
	CView::AssertValid();
}

void C计算机图形学实验二View::Dump(CDumpContext& dc) const
{
	CView::Dump(dc);
}

C计算机图形学实验二Doc* C计算机图形学实验二View::GetDocument() const // 非调试版本是内联的
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(C计算机图形学实验二Doc)));
	return (C计算机图形学实验二Doc*)m_pDocument;
}
#endif //_DEBUG


// C计算机图形学实验二View 消息处理程序


//void C计算机图形学实验二View::OnActivate(UINT nState, CWnd* pWndOther, BOOL bMinimized)
//{
//	CView::OnActivate(nState, pWndOther, bMinimized);
//
//	// TODO: 在此处添加消息处理程序代码
//}


void C计算机图形学实验二View::OnLButtonDown(UINT nFlags, CPoint point)
{
	// TODO: 在此添加消息处理程序代码和/或调用默认值
	if (m_pixels != NULL) { ResetAllData(); 	Invalidate(true);
	}
	if (Pnts == 0) {
		points = new Point[20];
	}
	points[Pnts].x=point.x;
	points[Pnts++].y=point.y;
	CView::OnLButtonDown(nFlags, point);
}


void C计算机图形学实验二View::OnRButtonDown(UINT nFlags, CPoint point)
{
	// TODO: 在此添加消息处理程序代码和/或调用默认值
	//右键画图
	if(m_pixels==NULL)
	{
		if (Pnts != 0&&Pnts!=1) {
			m_ET.size = 1000;
			if (!initET(m_ET)) AfxMessageBox(_T("ERROR mem"));
			if (!createET(points, Pnts, m_ET)) AfxMessageBox(_T("ERROR mem"));;

			if (!initAET(&m_ET, m_top)) AfxMessageBox(_T("ERROR mem"));
			polygonFill(&m_ET, m_top, m_pixels);

		}

	}
	else {
		ResetAllData();
	}
	Invalidate(true);
	CView::OnRButtonDown(nFlags, point);
}
