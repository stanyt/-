// GraphicsView.cpp : implementation of the CGraphicsView class
//

#include "stdafx.h"
#include "Graphics.h"

#include "GraphicsDoc.h"
#include "GraphicsView.h"
#include <iostream> 
//using namespace std;

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CGraphicsView

IMPLEMENT_DYNCREATE(CGraphicsView, CView)

BEGIN_MESSAGE_MAP(CGraphicsView, CView)
	//{{AFX_MSG_MAP(CGraphicsView)
	ON_WM_LBUTTONDOWN()
	//}}AFX_MSG_MAP
	// Standard printing commands
	ON_COMMAND(ID_FILE_PRINT, CView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_DIRECT, CView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_PREVIEW, CView::OnFilePrintPreview)

	ON_COMMAND(ID_Lambert, OnLambert)
	ON_COMMAND(ID_LMB_ML,OnLMB_ML)
	ON_COMMAND(ID_Phong,OnPhong)
	ON_COMMAND(ID_Phong_ML,OnPhong_ML)
	ON_COMMAND(ID_GouraudShading,OnGouraudShading)
	ON_COMMAND(ID_PhongShading,OnPhongShading)
	ON_COMMAND(ID_32783, &CGraphicsView::OnFlatShading)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CGraphicsView construction/destruction

CGraphicsView::CGraphicsView()
{
	// TODO: add construction code here

}

CGraphicsView::~CGraphicsView()
{

}

BOOL CGraphicsView::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: Modify the Window class or styles here by modifying
	//  the CREATESTRUCT cs

	return CView::PreCreateWindow(cs);
}

/////////////////////////////////////////////////////////////////////////////
// CGraphicsView drawing

void CGraphicsView::OnDraw(CDC* pDC)
{
	CGraphicsDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);
	// TODO: add draw code for native data here
}

/////////////////////////////////////////////////////////////////////////////
// CGraphicsView printing

BOOL CGraphicsView::OnPreparePrinting(CPrintInfo* pInfo)
{
	// default preparation
	return DoPreparePrinting(pInfo);
}

void CGraphicsView::OnBeginPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: add extra initialization before printing
}

void CGraphicsView::OnEndPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: add cleanup after printing
}

/////////////////////////////////////////////////////////////////////////////
// CGraphicsView diagnostics

#ifdef _DEBUG
void CGraphicsView::AssertValid() const
{
	CView::AssertValid();
}

void CGraphicsView::Dump(CDumpContext& dc) const
{
	CView::Dump(dc);
}

CGraphicsDoc* CGraphicsView::GetDocument() // non-debug version is inline
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CGraphicsDoc)));
	return (CGraphicsDoc*)m_pDocument;
}




#endif //_DEBUG

void CGraphicsView::OnLambert() ////Lambert漫反射模型
{
	m_Reality.Clear();//清除原有的景物和光源
	CObject3D* m_ball = new CObject3D();//构造新的景物
	m_ball->CreateBall(300,500,300,200);//创建一个球体
	
	Param param;//构造景物参数
	param.kra = 0.5;param.kga = 0.5;param.kba = 0.5;
	param.krd = 0.8;param.kgd = 0.8;param.kbd = 0.8;
	m_ball->SetParam(param);
	m_Reality.AddObject3D(m_ball);//添加景物

	LightParam light;//构造光源
	light.c1 = 0.25;light.c2 = 0.01;light.c3 = 0.0001;
	light.m_distance = 30;
	light.irl = 255;light.igl = 255;light.ibl = 255;
	light.xn = 0;light.yn = 0.5;light.zn = 0.5;
	m_Reality.AddLight(light);//添加光源
	
	m_Reality.SetIA(100,100,100);//设置泛光强度
	m_Reality.Lambert(this->GetDC());//使用Lambert漫反射光照模型进行绘制
	delete m_ball;
}

void CGraphicsView::OnLMB_ML()//多光源Lambert模型
{
	m_Reality.Clear();//清除原有的景物和光源
	CObject3D* m_ball = new CObject3D();//构造新的景物
	m_ball->CreateBall(300,500,300,200);//创建一个球体

	Param param;//构造景物参数
	param.kra = 0.3;param.kga = 0.5;param.kba = 0.2;
	param.krd = 0.3;param.kgd = 0.8;param.kbd = 0.6;
	m_ball->SetParam(param);
	m_Reality.AddObject3D(m_ball);//添加景物

	LightParam light;//构造光源1
	light.c1 = 0.25;light.c2 = 0.01;light.c3 = 0.0001;
	light.m_distance = 30;
	light.irl = 0;light.igl = 255;light.ibl = 255;
	light.xn = 1;light.yn = 0.5;light.zn = 0.5;
	m_Reality.AddLight(light);//添加光源1

	LightParam light1;//构造光源2
	light1.c1 = 0.25;light1.c2 = 0.01;light1.c3 = 0.0001;
	light1.m_distance = 30;
	light1.irl = 255;light1.igl = 0;light1.ibl = 0;
	light1.xn = -1;light1.yn = -0.5;light1.zn = 0.5;
	m_Reality.AddLight(light1);//添加光源2
	
	m_Reality.SetIA(100,100,100);//设置泛光强度
	m_Reality.Lambert(this->GetDC());//使用Lambert漫反射光照模型进行绘制
	delete m_ball;
}

void CGraphicsView::OnPhong() //Phong光照模型
{
	m_Reality.Clear();//清除原有的景物和光源
	CObject3D* m_ball = new CObject3D();//构造新的景物
	m_ball->CreateBall(300,500,300,200);//创建球体

	Param param;//景物光照参数
	param.kra = 0.5;param.kga = 0.5;param.kba = 0.5;
	param.krd = 0.8;param.kgd = 0.8;param.kbd = 0.8;
	param.krs = 0.3;param.kgs = 0.3;param.kbs = 0.3;
	param.n = 10;
	m_ball->SetParam(param);
	m_Reality.AddObject3D(m_ball);//添加景物

	LightParam light;//光源
	light.c1 = 0.25;light.c2 = 0.01;light.c3 = 0.0001;
	light.m_distance = 30;
	light.irl = 255;light.igl = 255;light.ibl = 255;
	light.xn = 0;light.yn = 0.5;light.zn = 0.5;
	m_Reality.AddLight(light);//添加光源

	m_Reality.SetIA(100,100,100);//设置泛光强度
	m_Reality.Phong(this->GetDC());//使用Phong局部光照模型进行绘制
	delete m_ball;
}

void CGraphicsView::OnPhong_ML() //多光源Phong光照模型
{
	m_Reality.Clear();//清除原有的景物和光源
	CObject3D* m_ball = new CObject3D();//构造新的景物
	m_ball->CreateBall(300,500,300,200);//创建球体

	Param param;//景物光照参数
	param.kra = 0.5;param.kga = 0.5;param.kba = 0.5;
	param.krd = 0.8;param.kgd = 0.8;param.kbd = 0.8;
	param.krs = 0.3;param.kgs = 0.3;param.kbs = 1;
	param.n = 10;
	m_ball->SetParam(param);
	m_Reality.AddObject3D(m_ball);//添加景物

	LightParam light;//光源1
	light.c1 = 0.25;light.c2 = 0.01;light.c3 = 0.0001;
	light.m_distance = 30;
	light.irl = 0;light.igl = 0;light.ibl = 255;
	light.xn = 1;light.yn = 0.5;light.zn = 0.5;
	m_Reality.AddLight(light);//添加光源1

	LightParam light1;//光源2
	light1.c1 = 0.25;light1.c2 = 0.01;light1.c3 = 0.0001;
	light1.m_distance = 30;
	light1.irl = 255;light1.igl = 255;light1.ibl = 255;
	light1.xn = -1;light1.yn = -0.5;light1.zn = 0.5;
	m_Reality.AddLight(light1);//添加光源2

	m_Reality.SetIA(100,100,100);//设置泛光强度
	m_Reality.Phong(this->GetDC());//使用Phong局部光照模型进行绘制
	delete m_ball;
}

void CGraphicsView::OnGouraudShading() //Gouraud Shading
{
	m_Reality.Clear();//清除原有的景物和光源
	CObject3D* m_ball = new CObject3D();//构造新的景物
	m_ball->CreateBall(300,500,300,200);//创建球体

	Param param;//景物光照参数
	param.kra = 0.5;param.kga = 0.5;param.kba = 0.5;
	param.krd = 0.8;param.kgd = 0.8;param.kbd = 0.8;
	param.krs = 0.3;param.kgs = 0.3;param.kbs = 0.3;
	param.n = 10;
	m_ball->SetParam(param);
	m_Reality.AddObject3D(m_ball);//添加景物

	LightParam light;//光源
	light.c1 = 0.25;light.c2 = 0.01;light.c3 = 0.0001;
	light.m_distance = 30;
	light.irl = 255;light.igl = 255;light.ibl = 255;
	light.xn = 0;light.yn = 0.5;light.zn = 0.5;
	m_Reality.AddLight(light);//添加光源

	m_Reality.SetIA(100,100,100);//设置泛光强度
	m_Reality.GouraudShading(this->GetDC());//Gouraud着色
	delete m_ball;
}

void CGraphicsView::OnPhongShading() 
{
	m_Reality.Clear();//清除原有的景物和光源
	CObject3D* m_ball = new CObject3D();//构造新的景物
	m_ball->CreateBall(300,500,300,200);//创建球体

	Param param;//景物光照参数
	param.kra = 0.5;param.kga = 0.5;param.kba = 0.5;
	param.krd = 0.8;param.kgd = 0.8;param.kbd = 0.8;
	param.krs = 0.3;param.kgs = 0.3;param.kbs = 0.3;
	param.n = 10;
	m_ball->SetParam(param);
	m_Reality.AddObject3D(m_ball);//添加景物

	LightParam light;//光源
	light.c1 = 0.25;light.c2 = 0.01;light.c3 = 0.0001;
	light.m_distance = 30;
	light.irl = 255;light.igl = 255;light.ibl = 255;
	light.xn = 0;light.yn = 0.5;light.zn = 0.5;
	m_Reality.AddLight(light);//添加光源

	m_Reality.SetIA(100,100,100);//设置泛光强度
	m_Reality.PhongShading(this->GetDC());//Phong着色
	delete m_ball;
}

/////////////////////////////////////////////////////////////////////////////
// CGraphicsView message handlers



void CGraphicsView::OnFlatShading()
{
	m_Reality.Clear();//清除原有的景物和光源
	CObject3D* m_ball = new CObject3D();//构造新的景物
	m_ball->CreateBall(300, 500, 300, 200);//创建球体

	Param param;//景物光照参数
	param.kra = 0.5; param.kga = 0.5; param.kba = 0.5;
	param.krd = 0.8; param.kgd = 0.8; param.kbd = 0.8;
	param.krs = 0.3; param.kgs = 0.3; param.kbs = 0.3;
	param.n = 10;
	m_ball->SetParam(param);
	m_Reality.AddObject3D(m_ball);//添加景物

	LightParam light;//光源
	light.c1 = 0.25; light.c2 = 0.01; light.c3 = 0.0001;
	light.m_distance = 30;
	light.irl = 255; light.igl = 255; light.ibl = 255;
	light.xn = 0; light.yn = 0.5; light.zn = 0.5;
	m_Reality.AddLight(light);//添加光源

	m_Reality.SetIA(100, 100, 100);//设置泛光强度

	Window w;
	if (w.DoModal() == IDOK) {
		m_Reality.FlatShading(GetDC(),w.ColorBtn.GetColor());
	}else m_Reality.FlatShading(GetDC(), RGB(255, 0, 0));
	

	delete m_ball;
}
