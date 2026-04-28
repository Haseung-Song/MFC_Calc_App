
// MFC_Calc_AppDlg.cpp: 구현 파일
//

#include "pch.h"
#include "framework.h"
#include "MFC_Calc_App.h"
#include "MFC_Calc_AppDlg.h"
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

// CMFCCalcAppDlg 대화 상자

CMFCCalcAppDlg::CMFCCalcAppDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_MFC_CALC_APP_DIALOG, pParent)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}


void CMFCCalcAppDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CMFCCalcAppDlg, CDialogEx)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_BN_CLICKED(IDC_BTN_1, &CMFCCalcAppDlg::OnBnClickedBtn1)
	ON_BN_CLICKED(IDC_BTN_2, &CMFCCalcAppDlg::OnBnClickedBtn2)
	ON_BN_CLICKED(IDC_BTN_3, &CMFCCalcAppDlg::OnBnClickedBtn3)
	ON_BN_CLICKED(IDC_BTN_4, &CMFCCalcAppDlg::OnBnClickedBtn4)
	ON_BN_CLICKED(IDC_BTN_5, &CMFCCalcAppDlg::OnBnClickedBtn5)
	ON_BN_CLICKED(IDC_BTN_6, &CMFCCalcAppDlg::OnBnClickedBtn6)
	ON_BN_CLICKED(IDC_BTN_7, &CMFCCalcAppDlg::OnBnClickedBtn7)
	ON_BN_CLICKED(IDC_BTN_8, &CMFCCalcAppDlg::OnBnClickedBtn8)
	ON_BN_CLICKED(IDC_BTN_9, &CMFCCalcAppDlg::OnBnClickedBtn9)
	ON_BN_CLICKED(IDC_BTN_0, &CMFCCalcAppDlg::OnBnClickedBtn0)
	ON_BN_CLICKED(IDC_BTN_CLEAR, &CMFCCalcAppDlg::OnBnClickedBtnClear)
	ON_BN_CLICKED(IDC_BTN_PLUS, &CMFCCalcAppDlg::OnBnClickedBtnPlus)
	ON_BN_CLICKED(IDC_BTN_MINUS, &CMFCCalcAppDlg::OnBnClickedBtnMinus)
	ON_BN_CLICKED(IDC_BTN_MUL, &CMFCCalcAppDlg::OnBnClickedBtnMul)
	ON_BN_CLICKED(IDC_BTN_DIV, &CMFCCalcAppDlg::OnBnClickedBtnDiv)
	ON_BN_CLICKED(IDC_BTN_EUQAL, &CMFCCalcAppDlg::OnBnClickedBtnEuqal)
END_MESSAGE_MAP()


// CMFCCalcAppDlg 메시지 처리기

BOOL CMFCCalcAppDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// 변수 초기화
	m_displayText = _T("0");
	m_leftValue = 0;
	m_rightValue = 0;
	m_result = 0;
	m_operator = 0;

	m_isNewInput = true;

	UpdateDisplay();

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

	return TRUE;  // 포커스를 컨트롤에 설정하지 않으면 TRUE를 반환합니다.
}


void CMFCCalcAppDlg::OnSysCommand(UINT nID, LPARAM lParam)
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
//  아래 코드가 필요합니다.  문서/뷰 모델을 사용하는 MFC 응용 프로그램의 경우에는
//  프레임워크에서 이 작업을 자동으로 수행합니다.

void CMFCCalcAppDlg::OnPaint()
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
	}
}


// 사용자가 최소화된 창을 끄는 동안에 커서가 표시되도록 시스템에서
// 이 함수를 호출합니다.
HCURSOR CMFCCalcAppDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}


// 1. 화면 갱신 함수
void CMFCCalcAppDlg::UpdateDisplay()
{
	SetDlgItemText(IDC_EDIT1, m_displayText);
}


// 2. 숫자 입력 함수
// 1) 새 숫자 입력 시작
// 2) 기존 숫자 뒤에 이어붙이기
// 1), 2) 후 3) 화면 갱신
void CMFCCalcAppDlg::AppendNumber(const CString& num)
{
	m_isOperator = num == _T("+")
		|| num == _T("-")
		|| num == _T("*")
		|| num == _T("/");
	// 새 숫자를 입력 할 때,
	if (m_isNewInput)
	{
		m_displayText = num;
		m_isNewInput = false;
	}
	else // 입력하지 않을 때,
	{
		// 문자열이 0이고, 연산자가 아닌 경우
		if (m_displayText == _T("0") && !m_isOperator)
		{
			m_displayText = num;
		}
		else
		{
			m_displayText += num;
		}

	}
	UpdateDisplay(); // 화면 갱신
}


// 3. 사칙 연산 함수
void CMFCCalcAppDlg::Calculate()
{
	switch (m_operator)
	{
	case _T('+'):
		m_result = m_leftValue + m_rightValue;
		break;
	case _T('-'):
		m_result = m_leftValue - m_rightValue;
		break;
	case _T('*'):
		m_result = m_leftValue * m_rightValue;
		break;
	case _T('/'):
		if (m_rightValue != 0)
		{
			m_result = m_leftValue / m_rightValue;
			break;
		}
	default:
		return;
	}

}


// 4. 계산 적용 함수
void CMFCCalcAppDlg::ApplyCalc(int& result, int number, TCHAR op)
{
	m_leftValue = result;
	m_rightValue = number;
	m_operator = op;

	Calculate();

	result = m_result;
}


void CMFCCalcAppDlg::OnBnClickedBtn1()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	AppendNumber(_T("1"));
}


void CMFCCalcAppDlg::OnBnClickedBtn2()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	AppendNumber(_T("2"));
}


void CMFCCalcAppDlg::OnBnClickedBtn3()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	AppendNumber(_T("3"));
}


void CMFCCalcAppDlg::OnBnClickedBtn4()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	AppendNumber(_T("4"));
}


void CMFCCalcAppDlg::OnBnClickedBtn5()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	AppendNumber(_T("5"));
}


void CMFCCalcAppDlg::OnBnClickedBtn6()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	AppendNumber(_T("6"));
}


void CMFCCalcAppDlg::OnBnClickedBtn7()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	AppendNumber(_T("7"));
}


void CMFCCalcAppDlg::OnBnClickedBtn8()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	AppendNumber(_T("8"));
}


void CMFCCalcAppDlg::OnBnClickedBtn9()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	AppendNumber(_T("9"));
}


void CMFCCalcAppDlg::OnBnClickedBtn0()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	AppendNumber(_T("0"));
}


void CMFCCalcAppDlg::OnBnClickedBtnClear()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	m_displayText = _T("0");
	m_leftValue = 0;
	m_operator = 0;
	m_isNewInput = true;

	UpdateDisplay(); // 화면 갱신
}


void CMFCCalcAppDlg::OnBnClickedBtnPlus()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	AppendNumber(_T("+"));
}


void CMFCCalcAppDlg::OnBnClickedBtnMinus()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	AppendNumber(_T("-"));
}


void CMFCCalcAppDlg::OnBnClickedBtnMul()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	AppendNumber(_T("*"));
}


void CMFCCalcAppDlg::OnBnClickedBtnDiv()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	AppendNumber(_T("/"));
}


void CMFCCalcAppDlg::OnBnClickedBtnEuqal()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	int result = 0;
	int number = 0;
	int strNum = 0;
	TCHAR op = _T('+'); // 첫 연산자는 '+'라고 가정을 함.

	if (m_displayText[0] == _T('-'))
	{
		op = _T('-');
		strNum = 1;
	}

	for (int i = strNum; i < m_displayText.GetLength(); i++)
	{
		TCHAR ch = m_displayText[i];

		// 1. 문자열이 숫자면 계속 이어 붙이기 (예: 1 -> 12 -> 123)
		if (_istdigit(ch))
		{
			number = number * 10 + (ch - '0');
		}

		// 2. 문자열이 연산자면 계산하기
		if (ch == '+' || ch == '-' || ch == '*' || ch == '/')
		{
			ApplyCalc(result, number, op);
			op = ch;
			number = 0;
		}

	}
	ApplyCalc(result, number, op); // 마지막 숫자도 같은 함수 처리
	m_displayText.Format(_T("%d"), result);
	UpdateDisplay();
}
