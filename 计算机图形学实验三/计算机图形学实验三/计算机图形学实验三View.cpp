
// 计算机图形学实验三View.cpp: C计算机图形学实验三View 类的实现
//

#include "pch.h"
#include "framework.h"
// SHARED_HANDLERS 可以在实现预览、缩略图和搜索筛选器句柄的
// ATL 项目中进行定义，并允许与该项目共享文档代码。
#ifndef SHARED_HANDLERS
#include "计算机图形学实验三.h"
#endif

#include "计算机图形学实验三Doc.h"
#include "计算机图形学实验三View.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif
#include<cmath>
char DEBUG[100];
#define PI 3.1415926535
// C计算机图形学实验三View

IMPLEMENT_DYNCREATE(C计算机图形学实验三View, CView)

BEGIN_MESSAGE_MAP(C计算机图形学实验三View, CView)
	// 标准打印命令
	ON_COMMAND(ID_FILE_PRINT, &CView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_DIRECT, &CView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_PREVIEW, &CView::OnFilePrintPreview)
	ON_WM_LBUTTONDOWN()
	ON_WM_RBUTTONDOWN()
	ON_WM_MOUSEMOVE()
	ON_WM_KEYDOWN()
	ON_COMMAND(ID_INPUTTRANS_INPUT, &C计算机图形学实验三View::OnInputtransInput)
	ON_COMMAND(ID_INPUTTRANS_32772, &C计算机图形学实验三View::OnInputtrans32772)
	ON_COMMAND(ID_INPUTTRANS_32773, &C计算机图形学实验三View::OnInputtrans32773)
	ON_WM_TIMER()
END_MESSAGE_MAP()

// C计算机图形学实验三View 构造/析构

C计算机图形学实验三View::C计算机图形学实验三View() noexcept
{
	// TODO: 在此处添加构造代码
	finish = false;
	followMouse = false;
	isAnim = false;
	MousePrevPoint = CPoint(0, 0);
	iw = new InputW();
	iw->pDoc = GetDocument();
}

C计算机图形学实验三View::~C计算机图形学实验三View()
{
}

BOOL C计算机图形学实验三View::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: 在此处通过修改
	//  CREATESTRUCT cs 来修改窗口类或样式

	return CView::PreCreateWindow(cs);
}

// C计算机图形学实验三View 绘图

void C计算机图形学实验三View::DDALine(CDC* pDC, int x0, int y0, int x1, int y1, COLORREF color)
{
	double dx, dy, e, x = x0, y = y0;
	dx = x1 - x0;
	dy = y1 - y0;
	e = fabs(dx) > fabs(dy) ? fabs(dx) : fabs(dy);
	if (e == 0) return;
	dx /= e;
	dy /= e;
	for (int i = 0; i < e; ++i) {
		pDC->SetPixel(int(x), int(y), color);
		x += dx;
		y += dy;
	}
}

void C计算机图形学实验三View::BRHCircle(CDC* pDC, int x0, int y0, int r, COLORREF color)
{
	int p, x = 0, y = r;
	p = 3 - 2 * r;
	for (; x <= y; ++x) {
		pDC->SetPixel(y + x0, x + y0, color);//沿45度角对称
		pDC->SetPixel(-y + x0, -x + y0, color);//沿原点对称
		pDC->SetPixel(-y + x0, x + y0, color);//沿y轴对称
		pDC->SetPixel(y + x0, -x + y0, color);//沿x轴对称
		pDC->SetPixel(x + x0, y + y0, color);
		pDC->SetPixel(-x + x0, -y + y0, color);//沿原点对称
		pDC->SetPixel(-x + x0, y + y0, color);//沿y轴对称
		pDC->SetPixel(x + x0, -y + y0, color);//沿x轴对称
		if (p >= 0) {
			p += 4 * (x - y) + 10;
			--y;
		}
		else {
			p += 4 * x + 6;
		}
	}
}

void C计算机图形学实验三View::drawObject(CDC* pDC, C计算机图形学实验三Doc::MyObject2D& obj)
{
	int i = 0;
	for (; i < obj.Pnts - 1; ++i)
		DDALine(pDC, obj.Vertexs[i].x, obj.Vertexs[i].y, obj.Vertexs[i + 1].x, obj.Vertexs[i + 1].y,RGB(i*8%255,i*3%255,i+5%255));
	if(obj.Pnts)
		DDALine(pDC, obj.Vertexs[0].x, obj.Vertexs[0].y, obj.Vertexs[obj.Pnts - 1].x, obj.Vertexs[obj.Pnts - 1].y, RGB(i * 8 % 255, i * 3 % 255, i + 5 % 255));
}

C计算机图形学实验三View::Vector3f C计算机图形学实验三View::Cross(const Matrix3f& m, const Vector3f& v)
{
	float x=0, y=0,w=0;
	float arr[3]={v.x,v.y,v.w};
	for (int i = 0; i < 3; ++i) x+=arr[i] * m.arr[i];
	for (int i = 0; i < 3; ++i) y+=arr[i] * m.arr[i+3];
	for (int i = 0; i < 3; ++i) w+=arr[i] * m.arr[i+6];
	Vector3f f;
	f << std::initializer_list<float>{x, y, w};
	return f;
}

C计算机图形学实验三View::Matrix3f C计算机图形学实验三View::Cross(const Matrix3f& l, const Matrix3f& r)
{
	Matrix3f f;
	for (int i = 0, k = 0; i < 9; i += 3) {
		for (int j = 0; j < 3; ++j,++k) {
			f.arr[k] = l.arr[i] * r.arr[j] + l.arr[i + 1] * r.arr[j + 3] + l.arr[i + 2] * r.arr[j + 6];

		}
	}
	return f;
}

C计算机图形学实验三View::Vector4f C计算机图形学实验三View::Cross(const Matrix4f& m, const Vector4f& v)
{
	float x = 0, y = 0, w = 0,z=0;
	float arr[4] = { v.x,v.y,v.z,v.w };
	for (int i = 0; i < 4; ++i) x += arr[i] * m.arr[i];
	for (int i = 0; i < 4; ++i) y += arr[i] * m.arr[i + 4];
	for (int i = 0; i < 4; ++i) y += arr[i] * m.arr[i + 8];
	for (int i = 0; i < 4; ++i) w += arr[i] * m.arr[i + 12];
	Vector4f f;
	f << std::initializer_list<float>{x, y, z,w};
	return f;
}

C计算机图形学实验三View::Matrix4f C计算机图形学实验三View::Cross(const Matrix4f& l, const Matrix4f& r)
{
	Matrix4f f;
	for (int i = 0, k = 0; i < 16; i += 4) {
		for (int j = 0; j < 4; ++j, ++k) {
			f.arr[k] = l.arr[i] * r.arr[j] + l.arr[i + 1] * r.arr[j + 4] + l.arr[i + 2] * r.arr[j + 8]+ l.arr[i + 3] * r.arr[j + 12];
		}
	}
	return f;
}

void C计算机图形学实验三View::myglTranslatef(float x, float y, C计算机图形学实验三Doc::MyObject2D& obj)
{
	
	Matrix3f move,translate;//变换矩阵
	move << std::initializer_list<float>{1,0,x,
										0,1,y,
										0,0,1};
	translate<<std::initializer_list<float>{1, 0, 0,
											0, 1, 0,
											0, 0, 1};
	translate = Cross( move,translate);
	Vector3f thePoint;

	for (int i = 0; i < obj.Pnts; ++i) {
		thePoint << std::initializer_list<float>{(float)obj.Vertexs[i].x, (float)obj.Vertexs[i].y, 1};
		thePoint = Cross(translate, thePoint);
		obj.Vertexs[i].x = thePoint.x;
		obj.Vertexs[i].y = thePoint.y;
	}

}

void C计算机图形学实验三View::myglRotatef(float angle/*弧度*/, float x, float y, C计算机图形学实验三Doc::MyObject2D& obj)
{
	Matrix3f move, translate,rotate;//变换矩阵
	move << std::initializer_list<float>{1, 0, -x,
												0, 1, -y,
												0, 0, 1};//先平移
	translate << std::initializer_list<float>{1, 0, 0,
		0, 1, 0,
		0, 0, 1};
	translate = Cross(move, translate);
	rotate << std::initializer_list<float>{cos(angle), -sin(angle), 0,
											sin(angle), cos(angle), 0,
											0, 0, 1};//绕原点旋转
	translate = Cross(rotate, translate);
	move << std::initializer_list<float>{1, 0, x,
										0, 1, y,
										0, 0, 1};//再平移回去
	translate = Cross(move, translate);
	Vector3f thePoint;
	for (int i = 0; i < obj.Pnts; ++i) {
		thePoint << std::initializer_list<float>{(float)obj.Vertexs[i].x, (float)obj.Vertexs[i].y, 1};
		thePoint = Cross(translate, thePoint);
		obj.Vertexs[i].x = thePoint.x;
		obj.Vertexs[i].y = thePoint.y;
	}
}

void C计算机图形学实验三View::myglScalef(float x, float y, C计算机图形学实验三Doc::MyObject2D& obj)
{
	Matrix3f translate,move;//变换矩阵
	translate << std::initializer_list<float>{x, 0, 0,
		0, y, 0,
		0, 0, 1};
	if (obj.Pnts) {
		obj.mid_x = 0;
		obj.mid_y = 0;
		for (int i = 0; i < GetDocument()->myobj.Pnts; ++i) {
			obj.mid_x += obj.Vertexs[i].x;
			obj.mid_y += obj.Vertexs[i].y;
		}
		obj.mid_x /= obj.Pnts;
		obj.mid_y /= obj.Pnts;
	}

	move << std::initializer_list<float>{1,0, -obj.mid_x,
											0,1, -obj.mid_y,
											0,0,1};
	translate=Cross(translate, move);
	move << std::initializer_list<float>{1, 0, obj.mid_x,
											0, 1, obj.mid_y,
											0, 0, 1};
	translate = Cross(move, translate);
	Vector3f thePoint;
	for (int i = 0; i < obj.Pnts; ++i) {
		thePoint << std::initializer_list<float>{(float)obj.Vertexs[i].x, (float)obj.Vertexs[i].y, 1};
		
		thePoint = Cross(translate, thePoint);
		obj.Vertexs[i].x = thePoint.x;
		obj.Vertexs[i].y = thePoint.y;
	}
}

void C计算机图形学实验三View::myglTranslatef3D(float x, float y, float z, MyObject3D& obj)
{
	Matrix4f move, translate;//变换矩阵
	move << std::initializer_list<float>{1, 0, 0, x,
										0, 1, 0, y,
										0, 0, 1,z,
										0,0,0,1};
	translate << std::initializer_list<float>{1, 0, 0, 0,
											0, 1, 0, 0,
											0, 0, 1, 0,
											0, 0, 0, 1};
	translate = Cross(move, translate);
	Vector4f thePoint;

	for (int i = 0; i < obj.Pnts; ++i) {
		thePoint << std::initializer_list<float>{(float)obj.Vertexs[i].x, (float)obj.Vertexs[i].y, (float)obj.Vertexs[i].z,1};
		thePoint = Cross(translate, thePoint);
		obj.Vertexs[i].x = thePoint.x;
		obj.Vertexs[i].y = thePoint.y;
		obj.Vertexs[i].z = thePoint.z;
	}
}

void C计算机图形学实验三View::myglRotatef3D(float angle, Axis& axis, MyObject3D& obj)
{
	Matrix4f  translate, rotate;//变换矩阵

	translate << std::initializer_list<float>{1, 0, 0,
		0, 1, 0,
		0, 0, 1};
	switch (axis)
	{
	case Axis::X:
		rotate << std::initializer_list<float>{1,0,0,0,
											   0,cos(angle), -sin(angle), 0,
											   0,sin(angle), cos(angle), 0,
											   0, 0, 0, 1};//绕原点旋转
		break; 
	case Axis::Y:
		rotate << std::initializer_list<float>{ cos(angle),0, sin(angle), 0,
											   0, 1, 0, 0,
											   -sin(angle),0, cos(angle), 0, 
											   0, 0, 0, 1};//绕原点旋转
		break;
	case Axis::Z:
		rotate << std::initializer_list<float>{  cos(angle), -sin(angle), 0,0,
											    sin(angle), cos(angle), 0,0,
											    0, 0, 1, 0,
											    0, 0, 0, 1};//绕原点旋转
		break;
	}

	translate = Cross(rotate, translate);

	Vector4f thePoint;
	for (int i = 0; i < obj.Pnts; ++i) {
		thePoint << std::initializer_list<float>{(float)obj.Vertexs[i].x, (float)obj.Vertexs[i].y,(float)obj.Vertexs[i].z, 1};
		thePoint = Cross(translate, thePoint);
		obj.Vertexs[i].x = thePoint.x;
		obj.Vertexs[i].y = thePoint.y;
		obj.Vertexs[i].z = thePoint.z;
	}
}



void C计算机图形学实验三View::myglScalef3D(float x, float y, float z,MyObject3D& obj)
{
	Matrix4f translate, move;//变换矩阵
	translate << std::initializer_list<float>{x, 0, 0,0,
											0, y, 0,0,
											0, 0, z,0,
											0,0,0,1};
	if (obj.Pnts) {
		for (int i = 0; i < GetDocument()->myobj.Pnts; ++i) {
			obj.mid_x += obj.Vertexs[i].x;
			obj.mid_y += obj.Vertexs[i].y;
			obj.mid_z += obj.Vertexs[i].z;
		}
		obj.mid_x /= obj.Pnts;
		obj.mid_y /= obj.Pnts;
		obj.mid_z /= obj.Pnts;
	}

	move << std::initializer_list<float>{1, 0,0, -obj.mid_x,
		0, 1,0, -obj.mid_y,
		0, 0, 1,-obj.mid_z,
		0,0,0,1};
	translate = Cross(translate, move);
	move << std::initializer_list<float>{1, 0, 0, obj.mid_x,
		0, 1, 0, obj.mid_y,
		0, 0, 1, obj.mid_z,
		0, 0, 0, 1};
	translate = Cross(move, translate);
	Vector4f thePoint;
	for (int i = 0; i < obj.Pnts; ++i) {
		thePoint << std::initializer_list<float>{(float)obj.Vertexs[i].x, (float)obj.Vertexs[i].y,(float)obj.Vertexs[i].z, 1};

		thePoint = Cross(translate, thePoint);
		obj.Vertexs[i].x = thePoint.x;
		obj.Vertexs[i].y = thePoint.y;
		obj.Vertexs[i].z = thePoint.z;
	}
}


//sprintf_s(DEBUG, 50, "%f,%f", iw->rotatePoint.x, iw->rotatePoint.y);
		//AfxMessageBox(CString(DEBUG));//没问题

void C计算机图形学实验三View::OnDraw(CDC* pDC)
{
	C计算机图形学实验三Doc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);
	if (!pDoc)
		return;
	
	if (iw->finishInput && GetDocument()->myobj.Pnts != 0) {
		myglTranslatef(iw->offsetX, iw->offsetY, GetDocument()->myobj);
		myglRotatef(iw->rotateAngle * PI / 180, iw->rotatePoint.x, iw->rotatePoint.y, GetDocument()->myobj);
		
		if(iw->scaleX!=0&&iw->scaleY!=0)
			myglScalef(iw->scaleX, iw->scaleY, GetDocument()->myobj);
		
		iw->finishInput = false;
	}

	drawObject(pDC, GetDocument()->myobj);
	// TODO: 在此处为本机数据添加绘制代码
}


// C计算机图形学实验三View 打印

BOOL C计算机图形学实验三View::OnPreparePrinting(CPrintInfo* pInfo)
{
	// 默认准备
	return DoPreparePrinting(pInfo);
}

void C计算机图形学实验三View::OnBeginPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: 添加额外的打印前进行的初始化过程
}

void C计算机图形学实验三View::OnEndPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: 添加打印后进行的清理过程
}


// C计算机图形学实验三View 诊断

#ifdef _DEBUG
void C计算机图形学实验三View::AssertValid() const
{
	CView::AssertValid();
}

void C计算机图形学实验三View::Dump(CDumpContext& dc) const
{
	CView::Dump(dc);
}

C计算机图形学实验三Doc* C计算机图形学实验三View::GetDocument() const // 非调试版本是内联的
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(C计算机图形学实验三Doc)));
	return (C计算机图形学实验三Doc*)m_pDocument;
}
#endif //_DEBUG


// C计算机图形学实验三View 消息处理程序


void C计算机图形学实验三View::OnLButtonDown(UINT nFlags, CPoint point)
{
	// TODO: 在此添加消息处理程序代码和/或调用默认值
	if (GetDocument()->myobj.Vertexs == NULL) {
		GetDocument()->myobj.Vertexs = new CPoint[20]();
	}
	GetDocument()->myobj.Vertexs[GetDocument()->myobj.Pnts] = point;
	++GetDocument()->myobj.Pnts;
	CView::OnLButtonDown(nFlags, point);
}


void C计算机图形学实验三View::OnRButtonDown(UINT nFlags, CPoint point)
{
	// TODO: 在此添加消息处理程序代码和/或调用默认值
	finish = true;
	followMouse = false;
	isAnim = false;
	KillTimer(1);
	if (GetDocument()->myobj.Pnts) {
		GetDocument()->myobj.mid_x = 0;
		GetDocument()->myobj.mid_y = 0;
		for (int i = 0; i < GetDocument()->myobj.Pnts; ++i) {
			GetDocument()->myobj.mid_x += GetDocument()->myobj.Vertexs[i].x;
			GetDocument()->myobj.mid_y += GetDocument()->myobj.Vertexs[i].y;
		}
		GetDocument()->myobj.mid_x /= GetDocument()->myobj.Pnts;
		GetDocument()->myobj.mid_y /= GetDocument()->myobj.Pnts;
	}
	Invalidate(true);
	CView::OnRButtonDown(nFlags, point);
}


void C计算机图形学实验三View::OnMouseMove(UINT nFlags, CPoint point)
{
	// TODO: 在此添加消息处理程序代码和/或调用默认值
	if (finish) {
		if (MousePrevPoint == CPoint(0, 0))
			MousePrevPoint = point;
		else {
			if (followMouse) {
				myglTranslatef(point.x - MousePrevPoint.x, point.y - MousePrevPoint.y, GetDocument()->myobj);
				Invalidate(true);
			}

			MousePrevPoint = point;
			
		}
	}
	if (iw->finishInput) Invalidate(true);
	CView::OnMouseMove(nFlags, point);
}


void C计算机图形学实验三View::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	// TODO: 在此添加消息处理程序代码和/或调用默认值
	if (finish) {
		switch (nChar)
		{
		case 'A':
			myglRotatef(PI*-90/180,MousePrevPoint.x, MousePrevPoint.y, GetDocument()->myobj);
			Invalidate(true);
			break;
		case 'D':
			myglRotatef(PI * 90 / 180, MousePrevPoint.x, MousePrevPoint.y, GetDocument()->myobj);
			Invalidate(true);
			break;
		case 'W':
			myglScalef(2, 2, GetDocument()->myobj);
			Invalidate(true);
			break;
		case 'S':
			myglScalef(0.5, 0.5, GetDocument()->myobj);
			Invalidate(true);
			break;
		}
	}
	CView::OnKeyDown(nChar, nRepCnt, nFlags);
}


void C计算机图形学实验三View::OnInputtransInput()
{
	// TODO: 在此添加命令处理程序代码
	iw->finishInput = false;

	iw->pDoc = GetDocument();
	iw->DoModal();
}


void C计算机图形学实验三View::OnInputtrans32772()
{
	followMouse = true;
	// TODO: 在此添加命令处理程序代码
}


void C计算机图形学实验三View::OnInputtrans32773()
{
	// TODO: 在此添加命令处理程序代码
	isAnim = true;
	SetTimer(1, 500, NULL);
}


void C计算机图形学实验三View::OnTimer(UINT_PTR nIDEvent)
{
	if (isAnim = true) {
		
		myglTranslatef(100, 0, GetDocument()->myobj);
		if(int(GetDocument()->myobj.mid_x)%2==0)
			myglScalef(1, 2, GetDocument()->myobj);
		else 
			myglScalef(1, 0.5, GetDocument()->myobj);
		myglRotatef(20 * PI / 180, GetDocument()->myobj.mid_x, GetDocument()->myobj.mid_y, GetDocument()->myobj);
		
		Invalidate(true);
	}
		
	CView::OnTimer(nIDEvent);
}
