#include <iostream>
#include <gl/glew.h>
#include <gl/freeglut.h>
#include <gl/freeglut_ext.h>
#include <random>


GLvoid drawScene(GLvoid);
GLvoid Reshape(int w, int h);
GLvoid Keyboard(unsigned char key, int x, int y);
GLvoid mouseclick(int button, int state, int x, int y);
GLfloat transformx(int x);
GLfloat transformy(int y);
GLvoid initRectangles();
GLvoid Timer(int value);
bool isPointInRectangle(float px, float py, const struct rectangle& rect);
void divideRectangle(int index);



struct rectangle {
	float x, y;
	float r, g, b;
	float size; // 사각형 크기
	float vx,vy;
	bool isMoving;
	bool active;
	bool nrect;
};

rectangle rectangles[100];
int rectCount = 0; // 생성된 사각형 갯수
const float MIN_SIZE = 0.02f;

std::random_device rd;
std::mt19937 gen(rd());

void initRectangles() {
	for(int i = 0; i < 100; i++) {
		rectangles[i].active = false;
		rectangles[i].size = 0.0f;
	}
	rectCount = 0;
	// 5 ~ 10개 사이의 랜덤한 개수 결정
	std::uniform_int_distribution<int> count_dis(5, 10);
	rectCount = count_dis(gen);

	// 크기 범위
	std::uniform_real_distribution<float> size_dis(0.05f, 0.2f);

	// 위치 범위: 사각형이 화면 밖으로 나가지 않도록 설정
	std::uniform_real_distribution<float> pos_dis(-0.8f, 0.8f);

	// 색상값
	std::uniform_real_distribution<float> color_dis(0.0f, 1.0f);

	std::cout << "생성된 사각형 개수: " << rectCount << std::endl;

	for (int i = 0; i < rectCount; i++) {
		rectangles[i].x = pos_dis(gen);
		rectangles[i].y = pos_dis(gen);
		rectangles[i].size = size_dis(gen);
		rectangles[i].r = color_dis(gen);
		rectangles[i].g = color_dis(gen);
		rectangles[i].b = color_dis(gen);
		rectangles[i].vx = 0.0f;
		rectangles[i].vy = 0.0f;
		rectangles[i].isMoving = false;
		rectangles[i].active = true;
		rectangles[i].nrect = false;
	}
}

bool isPointInRectangle(float px, float py, const rectangle& rect) {
	if (!rect.active) return false;

	float halfSize = rect.size / 2.0f;
	return (px >= rect.x - halfSize && px <= rect.x + halfSize &&
		py >= rect.y - halfSize && py <= rect.y + halfSize);
}

// 사각형을 4등분하여 새로운 사각형들 생성
void divideRectangle(int index) {
	if (!rectangles[index].active) {
		std::cout << "비활성 사각형입니다." << std::endl;
		return;
	}

	rectangle& original = rectangles[index];
	float newSize = original.size / 2.0f;

	std::cout << "분할 시도: 사각형 " << index << ", 원본 크기=" << original.size << ", 새 크기=" << newSize << std::endl;

	// 최소 크기보다 작으면 분할하지 않고 제거
	if (newSize < MIN_SIZE) {
		rectangles[index].active = false;
		rectCount--;
		std::cout << "사각형이 너무 작아서 제거됩니다." << std::endl;
		return;
	}


	std::uniform_int_distribution<int> anim_dis(0, 3);
	int anim = anim_dis(gen);

	int need = (anim == 3) ? 8 : 4;

	// 빈 슬롯 찾기
	int slots[8];
	int found = 0;

	for (int i = 0; i < 100 && found < need; i++) {
		if (!rectangles[i].active) {
			slots[found] = i;
			found++;
		}
	}

	if (found < need) {
		std::cout << "슬롯 부족" << std::endl;
		return;
	}

	// 원래 사각형 제거
	rectangles[index].active = false;
	rectCount--;

	float speed = 0.02f;

	if (anim == 3) {
		// 8방향
		float pos[8][2] = {
			{original.x, original.y + newSize},
			{original.x + newSize, original.y + newSize},
			{original.x + newSize, original.y},
			{original.x + newSize, original.y - newSize},
			{original.x, original.y - newSize},
			{original.x - newSize, original.y - newSize},
			{original.x - newSize, original.y},
			{original.x - newSize, original.y + newSize}
		};

		float vel[8][2] = {
			{0, speed}, {speed, speed}, {speed, 0}, {speed, -speed},
			{0, -speed}, {-speed, -speed}, {-speed, 0}, {-speed, speed}
		};

		for (int i = 0; i < 8; i++) {
			rectangles[slots[i]].x = pos[i][0];
			rectangles[slots[i]].y = pos[i][1];
			rectangles[slots[i]].size = newSize;
			rectangles[slots[i]].r = original.r;
			rectangles[slots[i]].g = original.g;
			rectangles[slots[i]].b = original.b;
			rectangles[slots[i]].vx = vel[i][0];
			rectangles[slots[i]].vy = vel[i][1];
			rectangles[slots[i]].isMoving = true;
			rectangles[slots[i]].active = true;
			rectangles[slots[i]].nrect = true;
			rectCount++;
		}
	}
	else {
		// 4개
		float offset = newSize / 2.0f;
		float pos[4][2] = {
			{original.x - offset, original.y + offset},
			{original.x + offset, original.y + offset},
			{original.x - offset, original.y - offset},
			{original.x + offset, original.y - offset}
		};

		float vel[4][2];

		if (anim == 0) {
			// 좌우상하
			vel[0][0] = -speed; vel[0][1] = 0;
			vel[1][0] = 0;  vel[1][1] = speed;
			vel[2][0] = 0;      vel[2][1] = -speed;
			vel[3][0] = speed;      vel[3][1] =0;
		}
		else if (anim == 1) {
			// 대각선
			vel[0][0] = -speed; vel[0][1] = speed;
			vel[1][0] = speed;  vel[1][1] = speed;
			vel[2][0] = -speed; vel[2][1] = -speed;
			vel[3][0] = speed;  vel[3][1] = -speed;
		}
		else {
			// 같은 방향 (anim == 2)
			std::uniform_int_distribution<int> dir_dis(0, 3);
			int dir = dir_dis(gen);

			if (dir == 0) { // 오른쪽
				vel[0][0] = vel[1][0] = vel[2][0] = vel[3][0] = speed;
				vel[0][1] = vel[1][1] = vel[2][1] = vel[3][1] = 0;
			}
			else if (dir == 1) { // 왼쪽
				vel[0][0] = vel[1][0] = vel[2][0] = vel[3][0] = -speed;
				vel[0][1] = vel[1][1] = vel[2][1] = vel[3][1] = 0;
			}
			else if (dir == 2) { // 위
				vel[0][0] = vel[1][0] = vel[2][0] = vel[3][0] = 0;
				vel[0][1] = vel[1][1] = vel[2][1] = vel[3][1] = speed;
			}
			else { // 아래
				vel[0][0] = vel[1][0] = vel[2][0] = vel[3][0] = 0;
				vel[0][1] = vel[1][1] = vel[2][1] = vel[3][1] = -speed;
			}
		}

		for (int i = 0; i < 4; i++) {
			rectangles[slots[i]].x = pos[i][0];
			rectangles[slots[i]].y = pos[i][1];
			rectangles[slots[i]].size = newSize;
			rectangles[slots[i]].r = original.r;
			rectangles[slots[i]].g = original.g;
			rectangles[slots[i]].b = original.b;
			rectangles[slots[i]].vx = vel[i][0];
			rectangles[slots[i]].vy = vel[i][1];
			rectangles[slots[i]].isMoving = true;
			rectangles[slots[i]].active = true;
			rectangles[slots[i]].nrect = true;
			rectCount++;
		}
	}
}

void main(int argc, char** argv) {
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

	initRectangles();

	glutDisplayFunc(drawScene);
	glutReshapeFunc(Reshape);
	glutKeyboardFunc(Keyboard);
	glutMouseFunc(mouseclick);
	glutTimerFunc(16, Timer, 0); // 약 60 FPS

	
	glutMainLoop();
}
GLvoid drawScene() {

	glClearColor(1.0f, 1.0f, 1.0f, 1.0f); // r, g, b, a
	glClear(GL_COLOR_BUFFER_BIT);
	// -- 그리기 부분 구현
	

	// 사각형 그리기 - 모든 활성화된 사각형을 그림
	for (int i = 0; i < 100; i++) {
		if (rectangles[i].active) {
			glColor3f(rectangles[i].r, rectangles[i].g, rectangles[i].b);
			glRectf(rectangles[i].x - rectangles[i].size / 2, rectangles[i].y - rectangles[i].size / 2,
				rectangles[i].x + rectangles[i].size / 2, rectangles[i].y + rectangles[i].size / 2);
		}
	}

	// -- 그리기 관련 부분이 여기에 포함
	glutSwapBuffers();
}
GLvoid Reshape(int w, int h) {
	glViewport(0, 0, w, h);
}

GLvoid Keyboard(unsigned char key, int x, int y) {
	switch (key) {
	case'q':
		exit(0);
		break;
	}
}

GLvoid mouseclick(int button, int state, int x, int y) {
	if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
		float openglX = transformx(x);
		float openglY = transformy(y);

		std::cout << "마우스 클릭: (" << openglX << ", " << openglY << ")" << std::endl;

		// 클릭된 위치에 있는 사각형 찾기 (뒤에서부터 검사하여 가장 위에 있는 것 선택)
		for (int i = 99; i >= 0; i--) {
			if (rectangles[i].active && isPointInRectangle(openglX, openglY, rectangles[i])) {
				std::cout << "사각형 " << i << " 클릭됨!" << std::endl;
				divideRectangle(i);
				glutPostRedisplay();
				break;
			}
		}
	}
}
GLvoid Timer(int value) {
	bool needRedraw = false;
		// 움직이는 사각형 위치 업데이트
	for (int i = 0; i < 100; i++) {
		if (rectangles[i].active) {
			// 움직이는 사각형 위치 업데이트
			if (rectangles[i].isMoving) {
				rectangles[i].x += rectangles[i].vx;
				rectangles[i].y += rectangles[i].vy;
				needRedraw = true;
			}

			// 크기 점진적 감소 (분할된 사각형만)
			if (rectangles[i].nrect) {
				rectangles[i].size *= 0.95f;
				needRedraw = true;

				if (rectangles[i].size < MIN_SIZE) {
					rectangles[i].active = false;
					rectCount--;
				}
			}
			
		}
	}
	if (needRedraw) {
		glutPostRedisplay();
	}
	
	glutTimerFunc(16, Timer, 0); // 다음 타이머 설정
}

GLfloat transformx(int x) {
	return ((float)x / (800 / 2)) - 1.0f;
}
GLfloat transformy(int y) {
	return ((600 - (float)y) / (600 / 2)) - 1.0f;
}