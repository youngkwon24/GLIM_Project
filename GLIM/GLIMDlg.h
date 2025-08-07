
// GLIMDlg.h: 헤더 파일
//

#pragma once
#include <vector>


// CGLIMDlg 대화 상자
class CGLIMDlg : public CDialogEx
{
// 생성입니다.
public:
	CGLIMDlg(CWnd* pParent = nullptr);	// 표준 생성자입니다.

// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_GLIM_DIALOG };
#endif

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV 지원입니다.

private:
	CImage m_image;
	BOOL validimgPos(int x, int y);
	int nCircleNum;
// 구현입니다.
protected:
	HICON m_hIcon;

	// 생성된 메시지 맵 함수
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	DECLARE_MESSAGE_MAP()
public:
	CWinThread* m_pthread;
	static UINT AutoRandomThread(LPVOID pParam);

	CButton m_clear;	 // 초기화 버튼


	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnBnClickedBtnRandom();
	afx_msg void OnBnClickedBtnClear();

	void UpdateDisplay();	//이미지 그리기 생성, 중심 좌표 UI 표시
	void drawCircle(unsigned char*fm, int x, int y, int nRadius, int nGray);	//원 그리기
	bool isInCircle(int i, int j, int nCenterX, int nCenterY, int nRadius);		//원이 이미지 안에 있는지 체크
	bool GetCircumCircle(const CPoint& A, const CPoint& B, const CPoint& C, CPoint& center, double& radius);	//외접원, 반지름 계산
	void drawCircleOutline(unsigned char* fm, int cx, int cy, int radius, int gray);	//정원 그리기
	void setDefaultoption();	//초기화

	int m_radius;				// 원 반지름
	int m_thickness;			// 정원 두께
	int m_nDragIndex = -1;		
	bool m_bDragging = false;   // 마우스 드래그 중 여부
	bool m_bAutoRunning;

	std::vector<CPoint> m_vCircleCenters;	// CPoint 객체 정보 담기

	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnBnClickedBtnThread();
	afx_msg void OnDestroy();
};
