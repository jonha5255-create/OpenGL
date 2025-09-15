#include <iostream>
#include <gl/glew.h>
#include <gl/freeglut.h>
#include <gl/freeglut_ext.h>
#include <random>


GLvoid drawScene(GLvoid);
GLvoid Reshape(int w, int h);
GLvoid TimerFunction(int value);
GLvoid Keyboard(unsigned char key, int x, int y);

GLclampf R = 1.0f;
GLclampf G = 1.0f;
GLclampf B = 1.0f;
GLclampf A = 1.0f;
bool stop = true;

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

	glutDisplayFunc(drawScene);
	glutReshapeFunc(Reshape);
	glutKeyboardFunc(Keyboard);
	glutMainLoop();
}
GLvoid drawScene() {

	glClearColor(R, G, B, A); // r, g, b, a
	glClear(GL_COLOR_BUFFER_BIT);
	// -- 그리기 부분 구현
	// -- 그리기 관련 부분이 여기에 포함
	glutSwapBuffers();
}
GLvoid Reshape(int w, int h) {
	glViewport(0, 0, w, h);
}
GLvoid TimerFunction(int value) {
	if (value != 0) {
		R = (GLclampf)(rand() % 256) / 255.0f;
		G = (GLclampf)(rand() % 256) / 255.0f;
		B = (GLclampf)(rand() % 256) / 255.0f;
		A = 1.0f;
		glutPostRedisplay();
		if (stop) {
			glutTimerFunc(500, TimerFunction, 1);
		}
	}
}

GLvoid Keyboard(unsigned char key, int x, int y) {
	switch (key) {
	case 'c': // 청록색
		R = 0.0f; G = 1.0f; B = 1.0f; A = 1.0f;
		break;
	case 'm': // 자홍색
		R = 1.0f; G = 0.0f; B = 1.0f; A = 1.0f;
		break;
	case 'y': // 노랑색
		R = 1.0f; G = 1.0f; B = 0.0f; A = 1.0f;
		break;
	case 'a': // 랜덤색
		R = (GLclampf)(rand() % 256) / 255.0f;
		G = (GLclampf)(rand() % 256) / 255.0f;
		B = (GLclampf)(rand() % 256) / 255.0f;
		A = 1.0f;
		break;
	case 'w': // 백색
		R = 1.0f; G = 1.0f; B = 1.0f; A = 1.0f;
		break;
	case 'k': // 검정색
		R = 0.0f; G = 0.0f; B = 0.0f; A = 1.0f;
		break;
	case 't': // 타이머 설정 특정 시간마다 랜덤색
		stop = true;
		glutTimerFunc(500, TimerFunction, 1);
		break;
	case 's': // 타이머 종료
		stop = false;
		break;
	case 'q': // 프로그램 종료
		exit(0);
		break;
	}
	glutPostRedisplay();
}