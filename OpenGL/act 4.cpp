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
	float oriX, oriY; // 원래 좌표
	float r, g, b;   // 색상
	float vx, vy; // 속도
	float size; // 크기
	float sizeV; // 크기 변화 속도
	float minSize, maxSize; // 최소 크기
	bool active;
};

constexpr int MAX_RECT = 5;
constexpr int History = 100;
Rectangleq rectangles[MAX_RECT];
int rectCount = 0;      // 현재 저장된 사각형 개수
bool isMoving = false; // 사각형이 움직이는 중인지 여부
bool zigzagMode = false; // 지그재그 모드 여부
bool colorChangeMode = false; // 색상 변경 모드 여부
bool sizeChangeMode = false; // 크기 변경 모드 여부
bool followani = false; //애니메이션 따라하기 모드

int leaderindex = -1;
struct Position {
	float x, y;
};
Position leaderHis[History];
int historyindex = 0;
int followindex = 0;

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
	static std::uniform_int_distribution<int> dirDis(-1, 1);

	float speed = speedDis(gen);
	vx = dirDis(gen) ? speed : -speed;
	vy = dirDis(gen) ? speed : -speed;
}

void getRandomSizeProperties(float& size, float& sizeSpeed, float& minSize, float& maxSize) {
	static std::random_device rd;
	static std::mt19937 gen(rd());
	static std::uniform_real_distribution<float> speedDis(0.001f, 0.005f);
	static std::uniform_real_distribution<float> rangeDis(0.03f, 0.2f);

	float range = rangeDis(gen);
	sizeSpeed = speedDis(gen);
	minSize = rangeDis(gen);
	maxSize = minSize + rangeDis(gen);
}

int getRandomPos() {
	if (rectCount <= 1) return -1;

	static std::random_device rd;
	static std::mt19937 gen(rd());
	static std::uniform_int_distribution<int> dis(0, rectCount - 1);

	return dis(gen);
}

void startFollow() {
	leaderindex = getRandomPos();
	if (leaderindex == -1) {
		return;
	}

	historyindex = 0;
	followindex = 0;

	leaderHis[0] = { rectangles[leaderindex].x, rectangles[leaderindex].y };
	followindex = 1;
}

void updateFollow() {
	if (!followani || leaderindex == -1) return;

	if(followindex < History) {
		leaderHis[followindex] = { rectangles[leaderindex].x, rectangles[leaderindex].y };
		followindex++;
	}
	else {
		leaderHis[historyindex] = { rectangles[leaderindex].x, rectangles[leaderindex].y };
		historyindex = (historyindex + 1) % History;
	}

	int delay = 5;
	int followOrder = 0;

	for (int i = 0; i < rectCount; ++i) {
		if (!rectangles[i].active || i == leaderindex) continue;

		followOrder++;
		int followDistance = followOrder * delay;
		int targethistoryindex;

		if (followindex < History) {
			targethistoryindex = std::max(0, followindex - 1 - followDistance);
		}
		else {
			targethistoryindex = (historyindex - followDistance + History) % History;
		}
		if (targethistoryindex >= 0 && (followindex < History ? targethistoryindex < followindex : true)) {
			rectangles[i].x = leaderHis[targethistoryindex].x;
			rectangles[i].y = leaderHis[targethistoryindex].y;
		}
	}

}


void updateRectangles() {
	if (!isMoving) return;


	for (int i = 0; i < rectCount; ++i) {
		if (!rectangles[i].active) continue;

		// 팔로우 모드에서는 리더만 움직임
		if (followani && i != leaderindex) {
			continue; // 팔로워들은 updateFollow에서 처리됨
		}

		float size = rectangles[i].size;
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
void zigzag() {
	if (!zigzagMode) return;

	
	for (int i = 0; i < rectCount; ++i) {
		if (!rectangles[i].active) continue;

		// 팔로우 모드에서는 리더만 움직임
		if (followani && i != leaderindex) {
			continue; // 팔로워들은 updateFollow에서 처리됨
		}

		float size = rectangles[i].size;
		
		// 지그재그 움직임 구현
		rectangles[i].x += rectangles[i].vx;
		if(rectangles[i].x >= 1.0f - size / 2 || rectangles[i].x <= -1.0f + size / 2) {
			rectangles[i].y += rectangles[i].vy; // 좌우 벽에 닿으면 방향 반전
		}
		if(rectangles[i].y >= 1.0f - size / 2 || rectangles[i].y <= -1.0f + size / 2) {
			rectangles[i].y -= -rectangles[i].vy; // 상하 벽에 닿으면 방향 반전
		}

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

void colorchange() {
	if (!colorChangeMode) return;

	for(int i = 0; i < rectCount; ++i) {
		if (!rectangles[i].active) continue;

		if(rectangles[i].active) {
			getRandomColor(rectangles[i].r, rectangles[i].g, rectangles[i].b);
		}
	}
}

void sizechange() {
	if(!sizeChangeMode) return;
	
	for (int i = 0; i < rectCount; ++i) {
		if (!rectangles[i].active) continue;

		rectangles[i].size += rectangles[i].sizeV;

		if (rectangles[i].size >= rectangles[i].maxSize || rectangles[i].size <= rectangles[i].minSize) {
			rectangles[i].sizeV = -rectangles[i].sizeV; // 크기 변화 방향 반전
			
			if(rectangles[i].size >= rectangles[i].maxSize) {
				rectangles[i].size = rectangles[i].maxSize;
			}
			if(rectangles[i].size <= rectangles[i].minSize) {
				rectangles[i].size = rectangles[i].minSize;
			}
		}
	}

}

void resetorigin() {
	for(int i = 0; i < rectCount; ++i) {
		if(rectangles[i].active) {
			rectangles[i].x = rectangles[i].oriX;
			rectangles[i].y = rectangles[i].oriY;
			rectangles[i].vx = 0.0f;
			rectangles[i].vy = 0.0f;
		}
	}
	isMoving = false;
	zigzagMode = false;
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
	glutInitWindowSize(800, 800);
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

	
	for (int i = 0; i < MAX_RECT; ++i) {
		if (!rectangles[i].active) continue;  // 활성 사각형만 그리기
		// 순서대로 그리기 (가장 오래된 것부터)
		const Rectangleq& rect = rectangles[i];
		float size = rect.size;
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


		rectangles[rectCount] = { fx, fy, fx, fy, r, g, b, vx, vy,0.1f,0.1f, 0.0f,0.0f, true};
		rectCount++;

		glutPostRedisplay();
	}
}

GLvoid Timer(int value) {
	updateRectangles();
	zigzag();
	updateFollow();
	sizechange();
	colorchange();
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
		zigzagMode = !zigzagMode;
		if (zigzagMode) {
			for (int i = 0; i < rectCount; ++i) {
				if (rectangles[i].active) {
					getRandomVelocity(rectangles[i].vx, rectangles[i].vy);
				}
			}
			std::cout << "지그재그 모드 시작\n";
		}
		else {
			std::cout << "지그재그 모드 중지\n";
		}
		break;
	case '3':
		sizeChangeMode = !sizeChangeMode;
		if (sizeChangeMode) {
			for (int i = 0; i < rectCount; ++i) {
				if (rectangles[i].active) {
					getRandomSizeProperties(rectangles[i].size, rectangles[i].sizeV, rectangles[i].minSize, rectangles[i].maxSize);
				}
			}
		}
		break;
	case '4':
		colorChangeMode = !colorChangeMode;
		colorchange();
		break;

	case '5':
		followani = !followani;
		if (followani) {
			startFollow();
		}
		else {
			leaderindex = -1;
			historyindex = 0;
			followindex = 0;
			std::cout << "애니메이션 따라하기 모드 중지\n";
		}
		break;

	case 's':
		isMoving = false;
		zigzagMode = false;
		sizeChangeMode = false;
		colorChangeMode = false;
		followani = false;
		break;
	case 'm':
		resetorigin();
		std::cout << "사각형 원래 위치로 초기화\n";
		break;
	case 'r': // 사각형 초기화
		for (int i = 0; i < MAX_RECT; ++i) {
			rectangles[i] = { -999.0f, -999.0f, 0.0f, 0.0f, 0.0f };
		}
		rectCount = 0;
		isMoving = false;
		zigzagMode = false;
		break;
	case'q':
		exit(0);
		break;
	}
	glutPostRedisplay();
}