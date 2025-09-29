#include <iostream>
#include <gl/glew.h>
#include <gl/freeglut.h>
#include <gl/freeglut_ext.h>
#include <random>
#include <vector>


GLvoid drawScene(GLvoid);
GLvoid Reshape(int w, int h);
GLvoid initRectangles();
GLvoid Mouseclick(int button, int state, int x, int y);
GLvoid Motion(int x, int y);
GLvoid keyboard(unsigned char key, int x, int y);
GLfloat tranformx(int x);
GLfloat tranformy(int y);
bool checkCollision(float eraseX, float eraseY, float eraseSize, float rectX, float rectY, float rectSize);
void removeRectangle(int index);
void addRectangle(float x, float y);

struct rectangle {
	float x, y;
	float r, g, b;
	bool isNewlyCreated; // 새로 생성된 사각형인지 표시
	int creationTime;    // 생성 시간 (충돌 무시 시간용)
};

//최대 40개까지 저장할수 있는 배열
rectangle rectangles[40];
int rectCount = 0; // 생성된 사각형 갯수
int frameCounter = 0; // 프레임 카운터
int removedCount = 0; // 제거된 사각형 갯수 (새로 만들 수 있는 개수)

//모든 사각형의 크기
const float RECT_SIZE = 0.08f;
const float ERASE_SIZE = RECT_SIZE * 2.0f;

bool eraseMode = false; // 지우기 모드 여부
float eraseX = 0.0f; 
float eraseY = 0.0f; // 지우기 원의 중심 좌표
float eraseSize = ERASE_SIZE; // 현재 지우개 크기
float eraseR = 0.0f, eraseG = 0.0f, eraseB = 0.0f; // 지우개 색상 (검정색으로 시작)


std::random_device rd;
std::mt19937 gen(rd());

bool checkCollision(float eraseX, float eraseY, float eraseSize, float rectX, float rectY, float rectSize) {
	float eraseLeft = eraseX - eraseSize / 2;
	float eraseRight = eraseX + eraseSize / 2;
	float eraseTop = eraseY + eraseSize / 2;
	float eraseBottom = eraseY - eraseSize / 2;

	float rectLeft = rectX - rectSize / 2;
	float rectRight = rectX + rectSize / 2;
	float rectTop = rectY + rectSize / 2;
	float rectBottom = rectY - rectSize / 2;

	// AABB (Axis-Aligned Bounding Box) 충돌 검사
	return !(eraseRight < rectLeft || eraseLeft > rectRight ||
		eraseTop < rectBottom || eraseBottom > rectTop);
}

void removeRectangle(int index) {
	// 배열에서 해당 인덱스의 사각형을 제거하고 뒤의 요소들을 앞으로 이동
	for (int i = index; i < rectCount - 1; i++) {
		rectangles[i] = rectangles[i + 1];
	}
	rectCount--;
	removedCount++; // 제거된 사각형 개수 증가
}
void addRectangle(float x, float y) {
	if (rectCount >= 40) {
		std::cout << "사각형 배열이 가득참!" << std::endl;
		return;
	}

	// 제거된 사각형이 없어서 새로 만들 수 없는 경우
	if (removedCount <= 0) {
		std::cout << "더 이상 새로운 사각형을 만들 수 없습니다!" << std::endl;
		std::cout << "(제거된 사각형: " << removedCount << "개)" << std::endl;
		return;
	}

	// 지우개와 겹치지 않는 안전한 위치 찾기
	float safeDistance = (eraseSize + RECT_SIZE) / 2 + 0.05f; // 충분한 거리 확보


	// 새로운 사각형 생성
	std::uniform_real_distribution<float> color_dis(0.0f, 1.0f);

	rectangles[rectCount].x = x;
	rectangles[rectCount].y = y;
	rectangles[rectCount].r = color_dis(gen);
	rectangles[rectCount].g = color_dis(gen);
	rectangles[rectCount].b = color_dis(gen);
	rectangles[rectCount].isNewlyCreated = true;
	rectangles[rectCount].creationTime = frameCounter;

	rectCount++;
	removedCount--; // 새로 만들 수 있는 개수 감소

	// 지우개 크기 감소 (기존 크기의 0.9배)
	eraseSize *= 0.9f;

	// 지우개 크기가 너무 작아지지 않도록 최소 크기 제한
	float minEraseSize = RECT_SIZE * 0.5f;
	if (eraseSize < minEraseSize) {
		eraseSize = minEraseSize;
	}

	std::cout << "새 사각형 생성! 위치: (" << x << ", " << y << ")" << std::endl;
	std::cout << "지우개 크기 감소: " << eraseSize << std::endl;
}


void main(int argc, char** argv) {
	// -- 윈도우 생성하기
	glutInit(&argc, argv);
	glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA);
	glutInitWindowPosition(0, 0);
	glutInitWindowSize(800, 600);
	glutCreateWindow("Example5");

	// -- GLEW 초기화하기
	glewExperimental = GL_TRUE;
	if (glewInit() != GLEW_OK) {
		std::cerr << "Unable to initialize GLEW" << std::endl;
		exit(EXIT_FAILURE);
	}
	else
		std::cout << "GLEW Initialized\n";

	initRectangles();

	glutDisplayFunc(drawScene);
	glutReshapeFunc(Reshape);
	glutMouseFunc(Mouseclick);
	glutMotionFunc(Motion);
	glutKeyboardFunc(keyboard);

	glutMainLoop();
}
GLvoid drawScene() {

	frameCounter++; // 프레임 카운터 증가

	glClearColor(1.0f, 1.0f, 1.0f, 1.0f); // r, g, b, a
	glClear(GL_COLOR_BUFFER_BIT);
	// -- 그리기 부분 구현
	for (int i = 0;i < rectCount; i++) {
		glColor3f(rectangles[i].r, rectangles[i].g, rectangles[i].b);
		glRectf(rectangles[i].x - RECT_SIZE / 2, rectangles[i].y - RECT_SIZE / 2,
			rectangles[i].x + RECT_SIZE / 2, rectangles[i].y + RECT_SIZE / 2);

	}

	if (eraseMode) {
		glColor3f(eraseR, eraseG, eraseB); // 지우개 색상
		glRectf(eraseX - eraseSize / 2, eraseY - eraseSize / 2,
			eraseX + eraseSize / 2, eraseY + eraseSize / 2);
	}

	// -- 그리기 관련 부분이 여기에 포함
	glutSwapBuffers();
}
GLvoid Reshape(int w, int h) {
	glViewport(0, 0, w, h);
}
GLvoid keyboard(unsigned char key, int x, int y) {
	switch (key) {
	case 'r':
		initRectangles();
		glutPostRedisplay(); // 화면 다시 그리기
		break;
	case'q':
		exit(0);
		break;
	}
}


void initRectangles() {
	// 20~40개 사이의 랜덤한 개수 결정
	std::uniform_int_distribution<int> count_dis(20, 40);
	rectCount = count_dis(gen);

	// 위치 범위: 사각형이 화면 밖으로 나가지 않도록 설정
	float maxPos = 0.9f - RECT_SIZE / 2;
	std::uniform_real_distribution<float> pos_dis(-maxPos, maxPos);

	// 색상값
	std::uniform_real_distribution<float> color_dis(0.0f, 1.0f);

	std::cout << "생성된 사각형 개수: " << rectCount << std::endl;
	std::cout << "모든 사각형 크기: " << RECT_SIZE << " (고정)" << std::endl;

	for (int i = 0; i < rectCount; i++) {
		rectangles[i].x = pos_dis(gen);
		rectangles[i].y = pos_dis(gen);
		rectangles[i].r = color_dis(gen);
		rectangles[i].g = color_dis(gen);
		rectangles[i].b = color_dis(gen);
	}
}

// 마우스 클릭 이벤트 처리
GLvoid Mouseclick(int button, int state, int x, int y) {
	if (button == GLUT_LEFT_BUTTON) {
		if (state == GLUT_DOWN) {
			// 왼쪽 마우스 버튼을 누르면 지우개 활성화
			eraseMode = true;
			eraseX = tranformx(x);
			eraseY = tranformy(y);

			// 새로 마우스를 누르면 검정색의 기존 크기로 초기화
			eraseSize = ERASE_SIZE;
			eraseR = 0.0f;
			eraseG = 0.0f;
			eraseB = 0.0f;

			std::cout << "지우개 활성화 - 위치: (" << eraseX << ", " << eraseY << ")" << std::endl;
		}
		else if (state == GLUT_UP) {
			// 왼쪽 마우스 버튼을 떼면 지우개 비활성화
			eraseMode = false;
			std::cout << "지우개 비활성화" << std::endl;
		}
		glutPostRedisplay(); // 화면 다시 그리기
	}
	else if (button == GLUT_RIGHT_BUTTON && state == GLUT_DOWN) {
		// 오른쪽 마우스 버튼을 누르면 새로운 사각형 생성
		float newX = tranformx(x);
		float newY = tranformy(y);
		addRectangle(newX, newY);
		glutPostRedisplay(); // 화면 다시 그리기
	}
}

// 마우스 드래그 이벤트 처리
GLvoid Motion(int x, int y) {
	if (eraseMode) {
		// tranformx, tranformy 함수 사용
		eraseX = tranformx(x);
		eraseY = tranformy(y);
		

		// 충돌 검사 및 사각형 제거
		for (int i = rectCount - 1; i >= 0; i--) {
			// 새로 생성된 사각형은 잠시 충돌 무시 (1초간)
			if (rectangles[i].isNewlyCreated && frameCounter - rectangles[i].creationTime < 10) {
				continue; // 이 사각형은 충돌 검사 건너뛰기
			}

			if (checkCollision(eraseX, eraseY, eraseSize, rectangles[i].x, rectangles[i].y, RECT_SIZE)) {
				std::cout << "충돌 감지! 사각형 " << i << " 제거" << std::endl;
				std::cout << "이전 지우개 크기: " << eraseSize << std::endl;

				// 지우개 색상을 부딪친 사각형 색상으로 변경
				eraseR = rectangles[i].r;
				eraseG = rectangles[i].g;
				eraseB = rectangles[i].b;

				// 지우개 크기 증가 (기존 크기의 1.1배)
				eraseSize *= 1.1f;

				removeRectangle(i);

				std::cout << "새 지우개 크기: " << eraseSize << std::endl;
			}
		}
	}
	glutPostRedisplay(); // 화면 다시 그리기
}


GLfloat tranformx(int x) {
	return ((float)x / (800 / 2)) - 1.0f;
}
GLfloat tranformy(int y) {
	return ((600 - (float)y) / (600 / 2)) - 1.0f;
}