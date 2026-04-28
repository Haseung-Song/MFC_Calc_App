
// MFC_Calc_AppDlg.h: 헤더 파일
//

#pragma once


// CMFCCalcAppDlg 대화 상자
class CMFCCalcAppDlg : public CDialogEx
{
	// 생성입니다.
public:
	CMFCCalcAppDlg(CWnd* pParent = nullptr);	// 표준 생성자입니다.

// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_MFC_CALC_APP_DIALOG };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV 지원입니다.


// 구현입니다.
protected:
	HICON m_hIcon;

	// 생성된 메시지 맵 함수
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	DECLARE_MESSAGE_MAP()

private:
	CString m_displayText; // 화면에 보여줄 문자열

	double m_leftValue;	   // 이전 값
	double m_rightValue;   // 다음 값

	int m_result;          // 결과 값

	TCHAR m_operator;	   // +, -, *, /
	bool m_isOperator;     // 연산자가 맞는지 여부
	bool m_isNewInput;	   // 연산자 누른 뒤 새 숫자 입력 여부

	void AppendNumber(const CString& num);             // 숫자 입력함수 선언
	void Calculate();                                  // 사칙 연산함수 선언
	void ApplyCalc(int& result, int number, TCHAR op); // 계산 적용함수 선언
	void UpdateDisplay();                              // 화면 갱신함수 선언

public:
	afx_msg void OnBnClickedBtn1();
	afx_msg void OnBnClickedBtn2();
	afx_msg void OnBnClickedBtn3();
	afx_msg void OnBnClickedBtn4();
	afx_msg void OnBnClickedBtn5();
	afx_msg void OnBnClickedBtn6();
	afx_msg void OnBnClickedBtn7();
	afx_msg void OnBnClickedBtn8();
	afx_msg void OnBnClickedBtn9();
	afx_msg void OnBnClickedBtn0();
	afx_msg void OnBnClickedBtnClear();
	afx_msg void OnBnClickedBtnPlus();
	afx_msg void OnBnClickedBtnMinus();
	afx_msg void OnBnClickedBtnMul();
	afx_msg void OnBnClickedBtnDiv();
	afx_msg void OnBnClickedBtnEuqal();
};
