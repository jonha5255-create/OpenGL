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
	float vx, vy;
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
	// 모든 사각형 초기화
	for (int i = 0; i < 100; i++) {
		rectangles[i].active = false;
		rectangles[i].size = 0.0f;
		rectangles[i].isMoving = false;
		rectangles[i].nrect = false;
		rectangles[i].vx = 0.0f;
		rectangles[i].vy = 0.0f;
		rectangles[i].x = 0.0f;
		rectangles[i].y = 0.0f;
		rectangles[i].r = 0.0f;
		rectangles[i].g = 0.0f;
		rectangles[i].b = 0.0f;
	}

	rectCount = 0;

	// 테스트용: 간단히 3개만 생성
	rectCount = 3;

	// 첫 번째 사각형 (빨간색)
	rectangles[0].x = -0.5f;
	rectangles[0].y = 0.5f;
	rectangles[0].size = 0.3f;
	rectangles[0].r = 1.0f;
	rectangles[0].g = 0.0f;
	rectangles[0].b = 0.0f;
	rectangles[0].active = true;
	rectangles[0].isMoving = false;
	rectangles[0].nrect = false;

	// 두 번째 사각형 (초록색)
	rectangles[1].x = 0.5f;
	rectangles[1].y = 0.5f;
	rectangles[1].size = 0.25f;
	rectangles[1].r = 0.0f;
	rectangles[1].g = 1.0f;
	rectangles[1].b = 0.0f;
	rectangles[1].active = true;
	rectangles[1].isMoving = false;
	rectangles[1].nrect = false;

	// 세 번째 사각형 (파란색)
	rectangles[2].x = 0.0f;
	rectangles[2].y = -0.5f;
	rectangles[2].size = 0.2f;
	rectangles[2].r = 0.0f;
	rectangles[2].g = 0.0f;
	rectangles[2].b = 1.0f;
	rectangles[2].active = true;
	rectangles[2].isMoving = false;
	rectangles[2].nrect = false;

	std::cout << "초기 사각형 3개 생성 완료" << std::endl;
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

	// 4개의 빈 슬롯을 순차적으로 찾기
	int slots[4];
	int slotsFound = 0;

	for (int i = 0; i < 100 && slotsFound < 4; i++) {
		if (!rectangles[i].active) {
			slots[slotsFound] = i;
			slotsFound++;
		}
	}

	// 충분한 빈 슬롯이 없으면 분할하지 않음
	if (slotsFound < 4) {
		std::cout << "충분한 빈 슬롯이 없습니다. 찾은 슬롯: " << slotsFound << std::endl;
		return;
	}

	std::cout << "사용할 슬롯: " << slots[0] << ", " << slots[1] << ", " << slots[2] << ", " << slots[3] << std::endl;

	// 4등분된 사각형들의 위치 (원본 사각형 기준으로 4등분)
	float offset = newSize / 2.0f;
	float positions[4][2] = {
		{original.x - offset, original.y + offset},   // 왼쪽 위
		{original.x + offset, original.y + offset},   // 오른쪽 위
		{original.x - offset, original.y - offset},   // 왼쪽 아래
		{original.x + offset, original.y - offset}    // 오른쪽 아래
	};

	// 4개 방향의 이동 속도
	float moveSpeed = 0.02f;
	float velocities[4][2] = {
		{-moveSpeed, moveSpeed},   // 왼쪽 위로
		{moveSpeed, moveSpeed},    // 오른쪽 위로
		{-moveSpeed, -moveSpeed},  // 왼쪽 아래로
		{moveSpeed, -moveSpeed}    // 오른쪽 아래로
	};

	// 원래 사각형을 먼저 비활성화
	rectangles[index].active = false;
	rectCount--;

	// 새로운 사각형들 생성
	for (int i = 0; i < 4; i++) {
		int slotIndex = slots[i];

		// 새로운 사각형 설정
		rectangles[slotIndex].x = positions[i][0];
		rectangles[slotIndex].y = positions[i][1];
		rectangles[slotIndex].size = newSize;
		rectangles[slotIndex].r = original.r;
		rectangles[slotIndex].g = original.g;
		rectangles[slotIndex].b = original.b;
		rectangles[slotIndex].vx = velocities[i][0];
		rectangles[slotIndex].vy = velocities[i][1];
		rectangles[slotIndex].isMoving = true;
		rectangles[slotIndex].active = true;
		rectangles[slotIndex].nrect = true;
		rectCount++;

		std::cout << "새 사각형 " << slotIndex << " 생성: 위치(" << rectangles[slotIndex].x << ", " << rectangles[slotIndex].y << "), 크기=" << rectangles[slotIndex].size << ", 속도(" << rectangles[slotIndex].vx << ", " << rectangles[slotIndex].vy << ")" << std::endl;
	}

	std::cout << "분할 완료! 현재 활성 사각형 수: " << rectCount << std::endl;
}

int main(int argc, char** argv) {
	// -- 윈도우 생성하기
	glutInit(&argc, argv);
	glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA);
	glutInitWindowPosition(0, 0);
	glutInitWindowSize(800, 600);
	glutCreateWindow("Rectangle Division Test");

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
	return 0;
}

GLvoid drawScene() {
	glClearColor(1.0f, 1.0f, 1.0f, 1.0f); // r, g, b, a
	glClear(GL_COLOR_BUFFER_BIT);

	// 사각형 그리기
	int drawnCount = 0;
	for (int i = 0; i < 100; i++) {
		if (rectangles[i].active) {
			glColor3f(rectangles[i].r, rectangles[i].g, rectangles[i].b);
			glRectf(rectangles[i].x - rectangles[i].size / 2, rectangles[i].y - rectangles[i].size / 2,
				rectangles[i].x + rectangles[i].size / 2, rectangles[i].y + rectangles[i].size / 2);
			drawnCount++;
		}
	}

	// 매 60프레임마다 상태 출력
	static int frameCount = 0;
	frameCount++;
	if (frameCount % 60 == 0) {
		std::cout << "현재 그려진 사각형 개수: " << drawnCount << std::endl;
	}

	glutSwapBuffers();
}

GLvoid Reshape(int w, int h) {
	glViewport(0, 0, w, h);
}

GLvoid Keyboard(unsigned char key, int x, int y) {
	switch (key) {
	case 'q':
	case 'Q':
		exit(0);
		break;
	}
}

GLvoid mouseclick(int button, int state, int x, int y) {
	if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
		float openglX = transformx(x);
		float openglY = transformy(y);

		std::cout << "\n=== 마우스 클릭: (" << openglX << ", " << openglY << ") ===" << std::endl;

		// 클릭된 위치에 있는 사각형 찾기
		bool found = false;
		for (int i = 99; i >= 0; i--) {
			if (rectangles[i].active && isPointInRectangle(openglX, openglY, rectangles[i])) {
				std::cout << "사각형 " << i << " 클릭됨! (위치: " << rectangles[i].x << ", " << rectangles[i].y << ", 크기: " << rectangles[i].size << ")" << std::endl;
				divideRectangle(i);
				glutPostRedisplay();
				found = true;
				break;
			}
		}

		if (!found) {
			std::cout << "클릭된 위치에 사각형이 없습니다." << std::endl;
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
				rectangles[i].size *= 0.995f; // 천천히 작아지도록
				needRedraw = true;

				if (rectangles[i].size < MIN_SIZE) {
					rectangles[i].active = false;
					rectCount--;
					std::cout << "사각형 " << i << "이 사라졌습니다." << std::endl;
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