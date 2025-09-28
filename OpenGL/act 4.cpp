#include <iostream>
#include <gl/glew.h>
#include <gl/freeglut.h>
#include <gl/freeglut_ext.h>
#include <random>
#include <vector>


GLvoid drawScene(GLvoid);
GLvoid Reshape(int w, int h);
GLvoid mouseClick(int button, int state, int x, int y);
GLvoid Keyboard(unsigned char key, int x, int y);
GLvoid Timer(int value);




struct Rectangleq {
	float x, y;      // 중심 좌표
	float r, g, b;   // 색상
	float vx, vy; // 속도
	bool active;
};

constexpr int MAX_RECT = 5;
Rectangleq rectangles[MAX_RECT];
int rectCount = 0;      // 현재 저장된 사각형 개수
bool isMoving = false; // 사각형이 움직이는 중인지 여부

void getRandomColor(float& r, float& g, float& b) {
	static std::random_device rd;
	static std::mt19937 gen(rd());
	static std::uniform_real_distribution<float> dis(0.0f, 1.0f);
	r = dis(gen);
	g = dis(gen);
	b = dis(gen);
}

void getRandomVelocity(float& vx, float& vy) {
	static std::random_device rd;
	static std::mt19937 gen(rd());
	static std::uniform_real_distribution<float> speedDis(0.005f, 0.05f);
	static std::uniform_int_distribution<int> dirDis(-1 , 1);

	float speed = speedDis(gen);
	vx = dirDis(gen) ? speed : -speed;
	vy = dirDis(gen) ? speed : -speed;
}

void updateRectangles() {
	if (!isMoving) return;

	float size = 0.1f;
	for (int i = 0; i < rectCount; ++i) {
		if (!rectangles[i].active) continue;

		// 위치 업데이트
		rectangles[i].x += rectangles[i].vx;
		rectangles[i].y += rectangles[i].vy;

		// 벽 충돌 검사 및 튕기기
		// 좌우 벽 (-1.0 ~ 1.0 범위에서 사각형 크기 고려)
		if (rectangles[i].x - size / 2 <= -1.0f || rectangles[i].x + size / 2 >= 1.0f) {
			rectangles[i].vx = -rectangles[i].vx;
			// 경계 안으로 위치 조정
			if (rectangles[i].x - size / 2 <= -1.0f) rectangles[i].x = -1.0f + size / 2;
			if (rectangles[i].x + size / 2 >= 1.0f) rectangles[i].x = 1.0f - size / 2;
		}

		// 상하 벽
		if (rectangles[i].y - size / 2 <= -1.0f || rectangles[i].y + size / 2 >= 1.0f) {
			rectangles[i].vy = -rectangles[i].vy;
			// 경계 안으로 위치 조정
			if (rectangles[i].y - size / 2 <= -1.0f) rectangles[i].y = -1.0f + size / 2;
			if (rectangles[i].y + size / 2 >= 1.0f) rectangles[i].y = 1.0f - size / 2;
		}
	}
}

void main(int argc, char** argv) {
	// 배열 초기화 - 화면 밖 좌표로 설정
	for (int i = 0; i < MAX_RECT; ++i) {
		rectangles[i] = { -999.0f, -999.0f, 0.0f, 0.0f, 0.0f };
	}

	// -- 윈도우 생성하기
	glutInit(&argc, argv);
	glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA);
	glutInitWindowPosition(0, 0);
	glutInitWindowSize(800, 600);
	glutCreateWindow("Example1");

	// -- GLEW 초기화하기
	glewExperimental = GL_TRUE;
	if (glewInit() != GLEW_OK) {
		std::cerr << "Unable to initialize GLEW" << std::endl;
		exit(EXIT_FAILURE);
	}
	else
		std::cout << "GLEW Initialized\n";

	glutDisplayFunc(drawScene);
	glutReshapeFunc(Reshape);
	glutMouseFunc(mouseClick);
	glutKeyboardFunc(Keyboard);
	glutTimerFunc(16, Timer, 0); // 약 60 FPS

	glutMainLoop();
}
GLvoid drawScene() {

	glClearColor(0.1f, 0.1f,0.1f, 1.0f); // r, g, b, a
	glClear(GL_COLOR_BUFFER_BIT);
	// -- 그리기 부분 구현

	float size = 0.1f; // 사각형 한 변의 길이
	for (int i = 0; i < MAX_RECT; ++i) {
		if (!rectangles[i].active) continue;  // 활성 사각형만 그리기
		// 순서대로 그리기 (가장 오래된 것부터)
		const Rectangleq& rect = rectangles[i];
		glColor3f(rect.r, rect.g, rect.b);
		glBegin(GL_QUADS);
		glVertex2f(rect.x - size / 2, rect.y - size / 2);
		glVertex2f(rect.x + size / 2, rect.y - size / 2);
		glVertex2f(rect.x + size / 2, rect.y + size / 2);
		glVertex2f(rect.x - size / 2, rect.y + size / 2);
		glEnd();
	}

	// -- 그리기 관련 부분이 여기에 포함
	glutSwapBuffers();
}
GLvoid Reshape(int w, int h) {
	glViewport(0, 0, w, h);
}

// 마우스 클릭 콜백
GLvoid mouseClick(int button, int state, int x, int y) {
	if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
		if (rectCount >= MAX_RECT) {
			return;
		}

		int width = glutGet(GLUT_WINDOW_WIDTH);
		int height = glutGet(GLUT_WINDOW_HEIGHT);
		float fx = (float)x / width * 2.0f - 1.0f;
		float fy = 1.0f - (float)y / height * 2.0f;

		float r, g, b;
		getRandomColor(r, g, b);

		float vx, vy;
		getRandomVelocity(vx, vy);

		rectangles[rectCount] = { fx, fy, r, g, b, vx, vy, true};
		rectCount++;

		glutPostRedisplay();
	}
}

GLvoid Timer(int value) {
	updateRectangles();
	glutPostRedisplay();
	glutTimerFunc(16, Timer, 0); // 다음 타이머 설정
}

GLvoid Keyboard(unsigned char key, int x, int y)
{
	switch (key) {
	case '1':
		isMoving = !isMoving;
		if (isMoving) {
			for (int i = 0; i < rectCount; ++i) {
				if (rectangles[i].active) {
					getRandomVelocity(rectangles[i].vx, rectangles[i].vy);
				}
			}
			std::cout << "사각형 움직임 시작\n";
		}
		else {
			std::cout << "사각형 움직임 중지\n";
		}
		break;
	case '2':
	case '3':
	case '4':
	case '5':
	case 's':
	case 'm':
	case 'r':
	
	case'q':
		exit(0);
		break;
	}
	glutPostRedisplay();
}