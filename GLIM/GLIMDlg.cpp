
// GLIMDlg.cpp: 구현 파일
//

#include "pch.h"
#include "framework.h"
#include "GLIM.h"
#include "GLIMDlg.h"
#include "afxdialogex.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// 응용 프로그램 정보에 사용되는 CAboutDlg 대화 상자입니다.

class CAboutDlg : public CDialogEx
{
public:
	CAboutDlg();

// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_ABOUTBOX };
#endif

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

// 구현입니다.
protected:
	DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialogEx(IDD_ABOUTBOX)
{
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialogEx)
END_MESSAGE_MAP()


// CGLIMDlg 대화 상자



CGLIMDlg::CGLIMDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_GLIM_DIALOG, pParent)
	, m_radius(0)
	, m_thickness(0)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CGLIMDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_EDIT_RADIUS, m_radius);
	DDX_Text(pDX, IDC_EDIT_THICKNESS, m_thickness);
	DDX_Control(pDX, IDC_BTN_CLEAR, m_clear);
}

BEGIN_MESSAGE_MAP(CGLIMDlg, CDialogEx)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_WM_LBUTTONDOWN()
	ON_BN_CLICKED(IDC_BTN_RANDOM, &CGLIMDlg::OnBnClickedBtnRandom)
	ON_BN_CLICKED(IDC_BTN_CLEAR, &CGLIMDlg::OnBnClickedBtnClear)
	ON_WM_MOUSEMOVE()
	ON_WM_LBUTTONUP()
	ON_BN_CLICKED(IDC_BTN_THREAD, &CGLIMDlg::OnBnClickedBtnThread)
	ON_WM_DESTROY()
END_MESSAGE_MAP()


// CGLIMDlg 메시지 처리기

BOOL CGLIMDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// 시스템 메뉴에 "정보..." 메뉴 항목을 추가합니다.

	// IDM_ABOUTBOX는 시스템 명령 범위에 있어야 합니다.
	ASSERT((IDM_ABOUTBOX & 0xFFF0) == IDM_ABOUTBOX);
	ASSERT(IDM_ABOUTBOX < 0xF000);

	CMenu* pSysMenu = GetSystemMenu(FALSE);
	if (pSysMenu != nullptr)
	{
		BOOL bNameValid;
		CString strAboutMenu;
		bNameValid = strAboutMenu.LoadString(IDS_ABOUTBOX);
		ASSERT(bNameValid);
		if (!strAboutMenu.IsEmpty())
		{
			pSysMenu->AppendMenu(MF_SEPARATOR);
			pSysMenu->AppendMenu(MF_STRING, IDM_ABOUTBOX, strAboutMenu);
		}
	}

	// 이 대화 상자의 아이콘을 설정합니다.  응용 프로그램의 주 창이 대화 상자가 아닐 경우에는
	//  프레임워크가 이 작업을 자동으로 수행합니다.
	SetIcon(m_hIcon, TRUE);			// 큰 아이콘을 설정합니다.
	SetIcon(m_hIcon, FALSE);		// 작은 아이콘을 설정합니다.

	// TODO: 여기에 추가 초기화 작업을 추가합니다.
	//--------------------------------------------------------------------------------------------------이미지 생성 시작
	int nWidth = 640;
	int nHeight = 480;
	int nBpp = 8;

	m_image.Create(nWidth, -nHeight, nBpp);
	if (nBpp == 8)
	{
		static RGBQUAD rgb[256];
		for (int i = 0; i < 256; i++)
		{
			rgb[i].rgbRed = rgb[i].rgbGreen = rgb[i].rgbBlue = i;
			//m_image.SetColorTable(0, 256, rgb);
		}
		m_image.SetColorTable(0, 256, rgb);
	}

	int nPitch = m_image.GetPitch();
	unsigned char* fm = (unsigned char*)m_image.GetBits(); //이미지의 첫 번째 포인터를 가져옴

	memset(fm, 0xff, nWidth * nHeight);
	//--------------------------------------------------------------------------------------------------이미지 생성 끝
	
	setDefaultoption();

	//--------------------------------------------------------------------------------------------------랜덤함수 구현
	nCircleNum = 0;
	m_vCircleCenters.clear();
	srand((unsigned)time(NULL));  // 랜덤 초기화
	//--------------------------------------------------------------------------------------------------
	m_pthread = NULL;

	return TRUE;  // 포커스를 컨트롤에 설정하지 않으면 TRUE를 반환합니다.
}

void CGLIMDlg::OnSysCommand(UINT nID, LPARAM lParam)
{
	if ((nID & 0xFFF0) == IDM_ABOUTBOX)
	{
		CAboutDlg dlgAbout;
		dlgAbout.DoModal();
	}
	else
	{
		CDialogEx::OnSysCommand(nID, lParam);
	}
}

// 대화 상자에 최소화 단추를 추가할 경우 아이콘을 그리려면
//  아래 코드가 필요합니다.  문서/뷰 모델을 사용하는 MFC 애플리케이션의 경우에는
//  프레임워크에서 이 작업을 자동으로 수행합니다.

void CGLIMDlg::OnPaint()
{
	if (IsIconic())
	{
		CPaintDC dc(this); // 그리기를 위한 디바이스 컨텍스트입니다.

		SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

		// 클라이언트 사각형에서 아이콘을 가운데에 맞춥니다.
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// 아이콘을 그립니다.
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CDialogEx::OnPaint();
		UpdateDisplay();
	}
}

// 사용자가 최소화된 창을 끄는 동안에 커서가 표시되도록 시스템에서
//  이 함수를 호출합니다.
HCURSOR CGLIMDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}

void CGLIMDlg::setDefaultoption()
{
	int iInitRadius = 20;
	CString strRadius;
	strRadius.Format(_T("%d"), iInitRadius);
	GetDlgItem(IDC_EDIT_RADIUS)->SetWindowTextW(strRadius);	// 반지름 Edit Control 값 20으로 시작 설정

	int iInitthickness = 3;
	CString strthickness;
	strthickness.Format(_T("%d"), iInitthickness);
	GetDlgItem(IDC_EDIT_THICKNESS)->SetWindowTextW(strthickness);	// 두께 값 3으로 시작 설정

	int nWidth = m_image.GetWidth();
	int nHeight = m_image.GetHeight();
	int nPitch = m_image.GetPitch();
	unsigned char* fm = (unsigned char*)m_image.GetBits();

	memset(fm, 0xFF, nPitch * nHeight);  // 흰색으로 초기화

	// 원 정보 초기화
	m_vCircleCenters.clear();
	nCircleNum = 0;

	UpdateDisplay();
}

void CGLIMDlg::OnDestroy()
{
	CDialogEx::OnDestroy();

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.'
	m_bAutoRunning = false;
}


void CGLIMDlg::UpdateDisplay()
{
	CClientDC dc(this);
	m_image.Draw(dc, 0, 0);

	dc.SetTextColor(RGB(255, 0, 0)); //빨간색 글씨
	dc.SetBkMode(TRANSPARENT);		 //배경 투명하게

	int nWidth = m_image.GetWidth();
	int mHeight = m_image.GetHeight();

	for (int i = 0; i < m_vCircleCenters.size(); i++)
	{
		CString strCoord;
		strCoord.Format(_T("(%d, %d)"), m_vCircleCenters[i].x, m_vCircleCenters[i].y);

		int x = m_vCircleCenters[i].x + 5;
		int y = m_vCircleCenters[i].y - 15;

		CSize textSize = dc.GetTextExtent(strCoord);
		
		if (x + textSize.cx > nWidth)
		{
			x = m_vCircleCenters[i].x - textSize.cx - 5; //왼쪽으로
		}
		if (y < 0)
		{
			y = m_vCircleCenters[i].y + 5; //아래로
		}

		//dc.TextOut(m_vCircleCenters[i].x + 5, m_vCircleCenters[i].y - 15, strCoord);
		dc.TextOut(x, y,strCoord);
	}

}


BOOL CGLIMDlg::validimgPos(int x, int y)
{
	int nWidth = m_image.GetWidth();
	int nHeight = m_image.GetHeight();
	CRect rect(0, 0, nWidth, nHeight);

	return rect.PtInRect(CPoint(x, y)); // 주어진 점이 사각형 안에 있는지 판단
										// 안에 있으면 true 아니면 false
}

void CGLIMDlg::drawCircle(unsigned char* fm, int x, int y, int nRadius, int nGray)
{
	int nCenterX = x + nRadius;
	int nCenterY = y + nRadius;
	int nPitch = m_image.GetPitch();

	for (int j = y; j < y + nRadius * 2; j++)
	{
		for (int i = x; i < x + nRadius * 2; i++)
		{
			if (isInCircle(i, j, nCenterX, nCenterY, nRadius)&& validimgPos(i,j))
			{
				fm[j * nPitch + i] = nGray;
			}
		}
	}
}

bool CGLIMDlg::isInCircle(int i, int j, int nCenterX, int nCenterY, int nRadius)
{
	bool bRet = false;

	double dX = i - nCenterX;
	double dY = j - nCenterY;
	double dDist = dX * dX + dY * dY;

	if (dDist < nRadius * nRadius)
	{
		bRet = true;
	}

	return bRet;
}

void CGLIMDlg::OnLButtonDown(UINT nFlags, CPoint point)
{
	int nRadius = GetDlgItemInt(IDC_EDIT_RADIUS);
	m_bDragging = false;
	m_nDragIndex = -1;

	for (int i = 0; i < m_vCircleCenters.size(); ++i)
	{
		CPoint center = m_vCircleCenters[i];
		int dx = point.x - center.x;
		int dy = point.y - center.y;

		if (dx * dx + dy * dy <= nRadius * nRadius)
		{
			m_nDragIndex = i;
			m_bDragging = true;
			SetCapture(); // 마우스 이벤트 캡처 시작
			break;
		}
	}

	if (!m_bDragging && m_vCircleCenters.size() < 3)			
	{
		// 기존 방식대로 새 원 추가
		unsigned char* fm = (unsigned char*)m_image.GetBits();
		drawCircle(fm, point.x - nRadius, point.y - nRadius, nRadius, 0);
		m_vCircleCenters.push_back(point);
		nCircleNum++;

		if (m_vCircleCenters.size() == 3)
		{
			CPoint center;
			double radius;
			if (GetCircumCircle(m_vCircleCenters[0], m_vCircleCenters[1], m_vCircleCenters[2], center, radius))
			{
				drawCircleOutline(fm, center.x, center.y, (int)radius, 0);
			}
		}
		UpdateDisplay();
	}
	CDialogEx::OnLButtonDown(nFlags, point);
}

void CGLIMDlg::OnBnClickedBtnRandom()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	nCircleNum = 3;

	int nRadius = GetDlgItemInt(IDC_EDIT_RADIUS);

	int nWidth = m_image.GetWidth();
	int nHeight = m_image.GetHeight();
	int nPitch = m_image.GetPitch();
	unsigned char* fm = (unsigned char*)m_image.GetBits();

	memset(fm, 0xff, nPitch * nHeight);

	m_vCircleCenters.clear();	// 기존에 저장된 3개의 원 위치 초기화 -> 새로 저장 위함

	// 기존 좌표를 랜덤 위치로 변경, 원 개수 만큼 반복
	for (int i = 0; i < nCircleNum; i++)
	{
		//ex) w = 640, radius = 20 -> 40px 제외, 600px 범위 내에서 난수 생성
		int randX = rand() % (nWidth - 2 * nRadius) + nRadius;	// 원이 이미지 밖으로 X
		int randY = rand() % (nHeight - 2 * nRadius) + nRadius; // 왼쪽 위쪽 여백 보장

		//m_vCircleCenters[i] = CPoint(randX, randY); // 이미 원이 3개가 그려져야 있어야 함 -> 값 덮어쓰기
													  // 백터가 비어 있거나 i보다 작으면 오류 발생	
		m_vCircleCenters.push_back(CPoint(randX, randY));
	}

	// 새 위치에 원 그리기
	int nGray = 0;
	for (int i = 0; i < nCircleNum; i++)
	{
		int cx = m_vCircleCenters[i].x;
		int cy = m_vCircleCenters[i].y;

		drawCircle(fm, cx - nRadius, cy - nRadius, nRadius, nGray);
	}

	if (m_vCircleCenters.size() == 3)
	{
		CPoint center;
		double radius;
		if (GetCircumCircle(m_vCircleCenters[0], m_vCircleCenters[1], m_vCircleCenters[2], center, radius))
		{
			drawCircleOutline(fm, center.x, center.y, (int)radius, 0); 
		}
	}

	UpdateDisplay();
}

bool CGLIMDlg::GetCircumCircle(const CPoint& A, const CPoint& B, const CPoint& C, CPoint& center, double& radius)
{
	double x1 = A.x, y1 = A.y;
	double x2 = B.x, y2 = B.y;
	double x3 = C.x, y3 = C.y;

	double a = x1 * (y2 - y3) - y1 * (x2 - x3) + x2 * y3 - x3 * y2;

	if (fabs(a) < 1e-6)
	{
		return false; // 일직선 상에 있음 (외접원 불가)
	}

	double b = (x1 * x1 + y1 * y1) * (y3 - y2) +
		(x2 * x2 + y2 * y2) * (y1 - y3) +
		(x3 * x3 + y3 * y3) * (y2 - y1);

	double c = (x1 * x1 + y1 * y1) * (x2 - x3) +
		(x2 * x2 + y2 * y2) * (x3 - x1) +
		(x3 * x3 + y3 * y3) * (x1 - x2);

	double cx = -b / (2 * a);
	double cy = -c / (2 * a);
	center = CPoint((int)cx, (int)cy);

	radius = sqrt((cx - x1) * (cx - x1) + (cy - y1) * (cy - y1));

	return true;
}

void CGLIMDlg::drawCircleOutline(unsigned char* fm, int cx, int cy, int radius, int gray)
{
	int nPitch = m_image.GetPitch();
	int nWidth = m_image.GetWidth();
	int nHeight = m_image.GetHeight();

	int thickness = GetDlgItemInt(IDC_EDIT_THICKNESS); // 원하는 테두리 두께

	double angleStep = 1.0 / radius;	//반지름이 클 수록 더 천천히 찍는다.

	for (double angle = 0; angle < 360.0; angle += angleStep)
	{
		double rad = angle * 3.141592 / 180.0;
		int baseX = (int)(cx + radius * cos(rad));
		int baseY = (int)(cy + radius * sin(rad));

		// 테두리 두께를 반영하여 주변 픽셀까지 칠함
		for (int dx = -thickness / 2; dx <= thickness / 2; ++dx)
		{
			for (int dy = -thickness / 2; dy <= thickness / 2; ++dy)
			{
				int x = baseX + dx;
				int y = baseY + dy;

				if (validimgPos(x, y))
				{
					fm[y * nPitch + x] = gray;
				}
			}
		}
	}
}

void CGLIMDlg::OnBnClickedBtnClear()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	setDefaultoption();
}


void CGLIMDlg::OnMouseMove(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	if (m_bDragging && m_nDragIndex != -1)
	{
		m_vCircleCenters[m_nDragIndex] = point;

		int nWidth = m_image.GetWidth();
		int nHeight = m_image.GetHeight();
		int nPitch = m_image.GetPitch();
		unsigned char* fm = (unsigned char*)m_image.GetBits();
		memset(fm, 0xff, nPitch * nHeight);

		int nRadius = GetDlgItemInt(IDC_EDIT_RADIUS);

		// 클릭 원 다시 그림
		for (const auto& pt : m_vCircleCenters)
			drawCircle(fm, pt.x - nRadius, pt.y - nRadius, nRadius, 0);

		// 외접원 재계산 및 그림
		if (m_vCircleCenters.size() == 3)
		{
			CPoint center;
			double radius;
			if (GetCircumCircle(m_vCircleCenters[0], m_vCircleCenters[1], m_vCircleCenters[2], center, radius))
			{
				drawCircleOutline(fm, center.x, center.y, (int)radius, 0);
			}
		}
		UpdateDisplay();
	}
	CDialogEx::OnMouseMove(nFlags, point);
}


void CGLIMDlg::OnLButtonUp(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	if (m_bDragging)
	{
		ReleaseCapture();
		m_bDragging = false;
		m_nDragIndex = -1;
	}
	CDialogEx::OnLButtonUp(nFlags, point);
}


void CGLIMDlg::OnBnClickedBtnThread()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.

	if (!m_bAutoRunning)
	{
		m_bAutoRunning = true;
		m_pthread = AfxBeginThread(AutoRandomThread, this);
	}
}

UINT CGLIMDlg::AutoRandomThread(LPVOID pParam)
{
	CGLIMDlg* pDlg = (CGLIMDlg*)pParam;

	for (int i = 0; i < 10; ++i)
	{
		if (pDlg->m_bAutoRunning)
		{
			::PostMessage(pDlg->GetSafeHwnd(), WM_COMMAND, MAKEWPARAM(IDC_BTN_RANDOM, BN_CLICKED),
				(LPARAM)pDlg->GetDlgItem(IDC_BTN_RANDOM)->GetSafeHwnd());
			Sleep(500);
		}
	}
	pDlg->m_bAutoRunning = false;
	return 0;
}
