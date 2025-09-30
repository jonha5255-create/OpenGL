#include <iostream>
#include <gl/glew.h>
#include <gl/freeglut.h>
#include <gl/freeglut_ext.h>
#include <random>


GLvoid drawScene(GLvoid);
GLvoid Reshape(int w, int h);
GLvoid Keyboard(unsigned char key, int x, int y);
GLvoid mouseclick(int button, int state, int x, int y);
GLvoid initRectangles();


struct rectangle {
	float x, y;
	float r, g, b;
	float size; // 사각형 크기
};

rectangle rectangles[10];
int rectCount = 0; // 생성된 사각형 갯수

std::random_device rd;
std::mt19937 gen(rd());

void initRectangles() {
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
	
	glutMainLoop();
}
GLvoid drawScene() {

	glClearColor(1.0f, 1.0f, 1.0f, 1.0f); // r, g, b, a
	glClear(GL_COLOR_BUFFER_BIT);
	// -- 그리기 부분 구현
	// 사각형 그리기
	for (int i = 0;i < rectCount; i++) {
		glColor3f(rectangles[i].r, rectangles[i].g, rectangles[i].b);
		glRectf(rectangles[i].x - rectangles[i].size / 2, rectangles[i].y - rectangles[i].size / 2,
		rectangles[i].x + rectangles[i].size / 2, rectangles[i].y + rectangles[i].size / 2);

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

	}
}