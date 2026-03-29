#include <windows.h>
#include "utils.h"
#include <exception>
#include <stdexcept>
#include <wchar.h>

#define REGISTRATION_ERROR_CODE 2

#define ID_BUTTON_1			101
#define ID_BUTTON_2			102
#define ID_BUTTON_3			103
#define ID_BUTTON_4			104
#define ID_BUTTON_5			105
#define ID_BUTTON_6			106
#define ID_BUTTON_7			107
#define ID_BUTTON_8			108
#define ID_BUTTON_9			109
#define ID_BUTTON_0			110

#define ID_BUTTON_ADD			201
#define ID_BUTTON_SUBTRACT		202
#define ID_BUTTON_MULTIPLY		203
#define ID_BUTTON_DIVIDE		204
#define ID_BUTTON_BRACKET_1		205
#define ID_BUTTON_BRACKET_2		206
#define ID_BUTTON_COS			207
#define ID_BUTTON_SIN			208
#define ID_BUTTON_TAN			209

#define ID_BUTTON_RESULT		300

#define ID_BUTTON_CLEAR			400

#define UNICODE_RANGE			0x10FFFF

const wchar_t window_name[] = L"Simple Calculator";

wchar_t display_buffer[256] = L"";

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
	switch (msg)
	{
	case WM_CREATE:
	{
		HWND hDisplay = CreateWindow(L"STATIC", display_buffer, WS_CHILD | WS_VISIBLE | SS_LEFT, 10, 10, 200, 25, hwnd, (HMENU)NULL, NULL, NULL);
		SetWindowLongPtr(hwnd, GWLP_USERDATA, (LONG_PTR)hDisplay);

		CreateWindow(L"BUTTON", L"1", WS_CHILD | WS_VISIBLE, 10, 50, 25, 25, hwnd, (HMENU)ID_BUTTON_1, NULL, NULL);
		CreateWindow(L"BUTTON", L"2", WS_CHILD | WS_VISIBLE, 40, 50, 25, 25, hwnd, (HMENU)ID_BUTTON_2, NULL, NULL);
		CreateWindow(L"BUTTON", L"3", WS_CHILD | WS_VISIBLE, 70, 50, 25, 25, hwnd, (HMENU)ID_BUTTON_3, NULL, NULL);

		CreateWindow(L"BUTTON", L"4", WS_CHILD | WS_VISIBLE, 10, 80, 25, 25, hwnd, (HMENU)ID_BUTTON_4, NULL, NULL);
		CreateWindow(L"BUTTON", L"5", WS_CHILD | WS_VISIBLE, 40, 80, 25, 25, hwnd, (HMENU)ID_BUTTON_5, NULL, NULL);
		CreateWindow(L"BUTTON", L"6", WS_CHILD | WS_VISIBLE, 70, 80, 25, 25, hwnd, (HMENU)ID_BUTTON_6, NULL, NULL);

		CreateWindow(L"BUTTON", L"7", WS_CHILD | WS_VISIBLE, 10, 110, 25, 25, hwnd, (HMENU)ID_BUTTON_7, NULL, NULL);
		CreateWindow(L"BUTTON", L"8", WS_CHILD | WS_VISIBLE, 40, 110, 25, 25, hwnd, (HMENU)ID_BUTTON_8, NULL, NULL);
		CreateWindow(L"BUTTON", L"9", WS_CHILD | WS_VISIBLE, 70, 110, 25, 25, hwnd, (HMENU)ID_BUTTON_9, NULL, NULL);
		CreateWindow(L"BUTTON", L"0", WS_CHILD | WS_VISIBLE, 40, 140, 25, 25, hwnd, (HMENU)ID_BUTTON_0, NULL, NULL);

		CreateWindow(L"BUTTON", L"=", WS_CHILD | WS_VISIBLE, 100, 140, 25, 25, hwnd, (HMENU)ID_BUTTON_RESULT, NULL, NULL);
		CreateWindow(L"BUTTON", L"+", WS_CHILD | WS_VISIBLE, 130, 140, 25, 25, hwnd, (HMENU)ID_BUTTON_ADD, NULL, NULL);
		CreateWindow(L"BUTTON", L"-", WS_CHILD | WS_VISIBLE, 160, 140, 25, 25, hwnd, (HMENU)ID_BUTTON_SUBTRACT, NULL, NULL);
		CreateWindow(L"BUTTON", L"*", WS_CHILD | WS_VISIBLE, 190, 140, 25, 25, hwnd, (HMENU)ID_BUTTON_MULTIPLY, NULL, NULL);
		CreateWindow(L"BUTTON", L"/", WS_CHILD | WS_VISIBLE, 220, 140, 25, 25, hwnd, (HMENU)ID_BUTTON_DIVIDE, NULL, NULL);
		CreateWindow(L"BUTTON", L"(", WS_CHILD | WS_VISIBLE, 100, 110, 25, 25, hwnd, (HMENU)ID_BUTTON_BRACKET_1, NULL, NULL);
		CreateWindow(L"BUTTON", L")", WS_CHILD | WS_VISIBLE, 130, 110, 25, 25, hwnd, (HMENU)ID_BUTTON_BRACKET_2, NULL, NULL);
		CreateWindow(L"BUTTON", L"sin", WS_CHILD | WS_VISIBLE, 160, 110, 50, 25, hwnd, (HMENU)ID_BUTTON_SIN, NULL, NULL);
		CreateWindow(L"BUTTON", L"cos", WS_CHILD | WS_VISIBLE, 220, 110, 50, 25, hwnd, (HMENU)ID_BUTTON_COS, NULL, NULL);
		CreateWindow(L"BUTTON", L"tan", WS_CHILD | WS_VISIBLE, 280, 110, 50, 25, hwnd, (HMENU)ID_BUTTON_TAN, NULL, NULL);

		CreateWindow(L"BUTTON", L"C", WS_CHILD | WS_VISIBLE, 120, 50, 25, 25, hwnd, (HMENU)ID_BUTTON_CLEAR, NULL, NULL);


		return 0;
	}
	case WM_CLOSE:
		DestroyWindow(hwnd);
		break;
	case WM_DESTROY:
		PostQuitMessage(0);
		break;
	case WM_COMMAND:
	{
		int len = UTILS::getWcharBufferLength(display_buffer);

		switch (LOWORD(wParam)) {
		case ID_BUTTON_0: display_buffer[len] = L'0'; break;
		case ID_BUTTON_1: display_buffer[len] = L'1'; break;
		case ID_BUTTON_2: display_buffer[len] = L'2'; break;
		case ID_BUTTON_3: display_buffer[len] = L'3'; break;
		case ID_BUTTON_4: display_buffer[len] = L'4'; break;
		case ID_BUTTON_5: display_buffer[len] = L'5'; break;
		case ID_BUTTON_6: display_buffer[len] = L'6'; break;
		case ID_BUTTON_7: display_buffer[len] = L'7'; break;
		case ID_BUTTON_8: display_buffer[len] = L'8'; break;
		case ID_BUTTON_9: display_buffer[len] = L'9'; break;


		case ID_BUTTON_ADD: display_buffer[len] = L'+'; break;
		case ID_BUTTON_SUBTRACT: display_buffer[len] = L'-'; break;
		case ID_BUTTON_DIVIDE: display_buffer[len] = L'/'; break;
		case ID_BUTTON_MULTIPLY: display_buffer[len] = L'*'; break;
		case ID_BUTTON_BRACKET_1: display_buffer[len] = L'('; break;
		case ID_BUTTON_BRACKET_2: display_buffer[len] = L')'; break;
		case ID_BUTTON_SIN:
			display_buffer[len] = L's';
			display_buffer[len + 1] = L'i';
			display_buffer[len + 2] = L'n';
			display_buffer[len + 3] = L'\0';
			len += 3;
			break;
		case ID_BUTTON_COS:
			display_buffer[len] = L'c';
			display_buffer[len + 1] = L'o';
			display_buffer[len + 2] = L's';
			display_buffer[len + 3] = L'\0';
			len += 3;
			break;
		case ID_BUTTON_TAN:
			display_buffer[len] = L't';
			display_buffer[len + 1] = L'a';
			display_buffer[len + 2] = L'n';
			display_buffer[len + 3] = L'\0';
			len += 3;
			break;

		case ID_BUTTON_RESULT:
		{
			HWND hResult = (HWND)GetWindowLongPtr(hwnd, GWLP_USERDATA);
			
			try {
				UTILS::getResult(display_buffer);
			}
			catch (const std::exception E) {
				MessageBox(hwnd, L"Invalid expression", L"Error", MB_ICONERROR | MB_OK);
				SetWindowText(hResult, L"");
				for(int i = 0; i < 256; i++) {
					display_buffer[i] = L'\0';
				}
				return 0;
			}
			
			int result = UTILS::getResult(display_buffer);

			try {
				int written = swprintf(display_buffer, 256, L"%d", result);
				if (written < 0 || written >= 256) {
					throw std::runtime_error("Buffer overflow");
				}

			}
			catch (const std::exception E) {
				MessageBox(hwnd, L"Result is too large to display", L"Error", MB_ICONERROR | MB_OK);
				SetWindowText(hResult, L"");
				return 0;
			}

			SetWindowText(hResult, display_buffer);

			return 0;
		}

		case ID_BUTTON_CLEAR:
		{
			display_buffer[0] = L'\0';
			HWND hDisplay = (HWND)GetWindowLongPtr(hwnd, GWLP_USERDATA);
			SetWindowText(hDisplay, display_buffer);
			return 0;
		}

		}

		display_buffer[len + 1] = L'\0';
		HWND hDisplay = (HWND)GetWindowLongPtr(hwnd, GWLP_USERDATA);

		SetWindowText(hDisplay, display_buffer);
		return 0;
	}



	default:
		return DefWindowProc(hwnd, msg, wParam, lParam);
	}
	return 0;
}


int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow)
{
	WNDCLASS wc = { 0 };
	wc.cbClsExtra = 0;
	wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
	wc.lpfnWndProc = WndProc;
	wc.lpszClassName = L"SimpleCalculatorClass";
	wc.hCursor = LoadCursor(NULL, IDC_ARROW);
	wc.hInstance = hInstance;
	wc.cbWndExtra = 0;
	wc.hIcon = LoadIcon(NULL, IDI_APPLICATION);
	wc.lpszMenuName = NULL;
	wc.style = CS_HREDRAW | CS_VREDRAW;

	if (!RegisterClass(&wc)) {
		MessageBox(NULL, L"Window registration failed.", L"Fatal error", MB_ICONERROR | MB_OK);
		exit(REGISTRATION_ERROR_CODE);
	}

	HWND hwnd = CreateWindow(
		wc.lpszClassName,
		window_name,
		WS_OVERLAPPEDWINDOW,
		CW_USEDEFAULT, CW_USEDEFAULT, 400, 300,
		NULL, NULL, hInstance, NULL
	);

	ShowWindow(hwnd, nCmdShow);
	UpdateWindow(hwnd);

	MSG msg;
	while (GetMessage(&msg, NULL, 0, 0) > 0) {
		TranslateMessage(&msg);
		DispatchMessage(&msg);
	}

	return 0;
}