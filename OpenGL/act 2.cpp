#include <iostream>
#include <gl/glew.h>
#include <gl/freeglut.h>
#include <gl/freeglut_ext.h>
#include <random>


using namespace std;

GLvoid drawScene(GLvoid);
GLvoid Reshape(int w, int h);
GLfloat tranformx(int x);
GLfloat tranformy(int y);

GLvoid glColor3f(GLfloat red, GLfloat green, GLfloat blue);
GLvoid glRectf(GLfloat x1, GLfloat y1, GLfloat x2, GLfloat y2);
GLvoid Mouseclick(int button, int state, int x, int y);
GLvoid glutPassiveMotionFunc(int x, int y);

struct rect {
	GLfloat x1 = 0.99f, y1= 0.99f, x2 = 0.01f, y2 = 0.01f;
	GLfloat R = (GLclampf)(rand() % 256) / 255.0f, G = (GLclampf)(rand() % 256) / 255.0f, B = (GLclampf)(rand() % 256) / 255.0f;
}r1, r2, r3, r4;
struct rect2 {
	GLfloat x1 = 0.99f, y1 = 0.99f, x2 = 0.01f, y2 = 0.01f;
}v1, v2, v3, v4;

GLfloat R = (GLclampf)(rand() % 256) / 255.0f, 
G = (GLclampf)(rand() % 256) / 255.0f, 
B = (GLclampf)(rand() % 256) / 255.0f;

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
	glutMouseFunc(Mouseclick);

	glutMainLoop();
}
GLvoid drawScene() {

	glClearColor(R,G,B, 1.0f); // r, g, b, a
	glClear(GL_COLOR_BUFFER_BIT);

	glColor3f(r1.R, r1.G,r1.B);
	glRectf(-r1.x1, r1.y1, -r1.x2, r1.y2);

	glColor3f(r2.R, r2.G, r2.B);
	glRectf(r2.x2, r2.y1, r2.x1, r2.y2);

	glColor3f(r3.R, r3.G, r3.B);
	glRectf(-r3.x1, -r3.y2, -r3.x2, -r3.y1);

	glColor3f(r4.R, r4.G, r4.B);
	glRectf(r4.x2, -r4.y2, r4.x1, -r4.y1);
	// -- 그리기 부분 구현
	// -- 그리기 관련 부분이 여기에 포함
	glutSwapBuffers();
}
GLvoid Reshape(int w, int h) {
	glViewport(0, 0, w, h);
}
GLvoid Mouseclick(int button, int state, int x, int y) { //사각형 내부 클릭시 색 랜덤
	if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN){
		if(-r1.x1 < tranformx(x) && tranformx(x) < r1.x2 &&  0 < tranformy(y) && tranformy(y) < r1.y1) {
			r1.R = (GLclampf)(rand() % 256) / 255.0f;
			r1.G = (GLclampf)(rand() % 256) / 255.0f;
			r1.B = (GLclampf)(rand() % 256) / 255.0f;
		}
		else if (r2.x2 < tranformx(x) && tranformx(x) < r2.x1 && 0 < tranformy(y) && tranformy(y) < r2.y1) {
			r2.R = (GLclampf)(rand() % 256) / 255.0f;
			r2.G = (GLclampf)(rand() % 256) / 255.0f;
			r2.B = (GLclampf)(rand() % 256) / 255.0f;
		}
		else if (-r3.x1 < tranformx(x) && tranformx(x) < -r3.x2 && -r3.y1 < tranformy(y) && tranformy(y) < 0) {
			r3.R = (GLclampf)(rand() % 256) / 255.0f;
			r3.G = (GLclampf)(rand() % 256) / 255.0f;
			r3.B = (GLclampf)(rand() % 256) / 255.0f;
		}
		else if (r4.x2 < tranformx(x) && tranformx(x) < r4.x1 && -r4.y1 < tranformy(y) && tranformy(y) < 0) {
			r4.R = (GLclampf)(rand() % 256) / 255.0f;
			r4.G = (GLclampf)(rand() % 256) / 255.0f;
			r4.B = (GLclampf)(rand() % 256) / 255.0f;
		}
		else {
			R = (GLclampf)(rand() % 256) / 255.0f;
			G = (GLclampf)(rand() % 256) / 255.0f;
			B = (GLclampf)(rand() % 256) / 255.0f;
		}
	}
	if (button == GLUT_RIGHT_BUTTON && state == GLUT_DOWN){
		if (-r1.x1 < tranformx(x) && tranformx(x) < r1.x2 && r1.y2 < tranformy(y) && tranformy(y) < r1.y1) {
			r1.x1 -= 0.01f; r1.x2 += 0.01f; r1.y1 -= 0.01f; r1.y2 += 0.01f;
		}
		else if (r2.x2 < tranformx(x) && tranformx(x) < r2.x1 && r2.y2 < tranformy(y) && tranformy(y) < r2.y1) {
			r2.x1 -= 0.01f; r2.x2 += 0.01f; r2.y1 -= 0.01f; r2.y2 += 0.01f;
		}
		else if (-r3.x1 < tranformx(x) && tranformx(x) < -r3.x2 && -r3.y1 < tranformy(y) && tranformy(y) < -r3.y2) {
			r3.x1 -= 0.01f; r3.x2 += 0.01f; r3.y1 -= 0.01f; r3.y2 += 0.01f;
		}
		else if (r4.x2 < tranformx(x) && tranformx(x) < r4.x1 && -r4.y1 < tranformy(y) && tranformy(y) < -r4.y2) {
			r4.x1 -= 0.01f; r4.x2 += 0.01f; r4.y1 -= 0.01f; r4.y2 += 0.01f;
		}

		else if (-v1.x1 < tranformx(x) && tranformx(x) < v1.x2 && v1.y2 < tranformy(y) && tranformy(y) < v1.y1) {
			r1.x1 += 0.01f; r1.x2 -= 0.01f; r1.y1 +=0.01f; r1.y2 -= 0.01f;
		}
		else if (v2.x2 < tranformx(x) && tranformx(x) < v2.x1 && v2.y2 < tranformy(y) && tranformy(y) < v2.y1) {
			r2.x1 += 0.01f; r2.x2 -= 0.01f; r2.y1 += 0.01f; r2.y2 -= 0.01f;
		}
		else if (-v3.x1 < tranformx(x) && tranformx(x) < -v3.x2 && -v3.y1 < tranformy(y) && tranformy(y) < -v3.y2) {
			r3.x1 += 0.01f; r3.x2 -= 0.01f; r3.y1 += 0.01f; r3.y2 -= 0.01f;
		}
		else if (v4.x2 < tranformx(x) && tranformx(x) < v4.x1 && -v4.y1 < tranformy(y) && tranformy(y) < -v4.y2) {
			r4.x1 += 0.01f; r4.x2 -= 0.01f; r4.y1 += 0.01f; r4.y2 -= 0.01f;
		}

	}


}

GLvoid glRectf(GLfloat x1, GLfloat y1, GLfloat x2, GLfloat y2) {
	GLfloat vertices[4][2] = {
		{x1, y1}, {x2, y1}, {x2, y2}, {x1, y2}
	};
	glBegin(GL_QUADS);
	for (int i = 0; i < 4; i++) {
		glVertex2f(vertices[i][0], vertices[i][1]);
	}
	glEnd();
}

GLvoid glColor3f(GLfloat red, GLfloat green, GLfloat blue) {
	GLfloat color[3] = { red, green, blue };
	red = (float)(rand() % 256) / 255.0f;
	green = (float)(rand() % 256) / 255.0f;
	blue = (float)(rand() % 256) / 255.0f;
	glColor3fv(color);
}

GLvoid glutPassiveMotionFunc(int x, int y) {
	cout << "x: " << x << " y: " << y << endl;
}
GLfloat tranformx(int x) {
	return ((float)x / (800 / 2)) - 1.0f;
}
GLfloat tranformy(int y) {
	return ((600 - (float)y) / (600 / 2)) - 1.0f;
}