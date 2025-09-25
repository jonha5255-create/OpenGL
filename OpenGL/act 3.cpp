#include <iostream>
#include <gl/glew.h>
#include <gl/freeglut.h>
#include <gl/freeglut_ext.h>
#include <random>

#define MAX_RECT 30


GLvoid drawScene(GLvoid);
GLvoid Reshape(int w, int h);
GLvoid Keyboard(unsigned char key, int x, int y);
GLvoid glColor3f(GLfloat red, GLfloat green, GLfloat blue);
GLvoid glRectf(GLfloat x1, GLfloat y1, GLfloat x2, GLfloat y2);
GLvoid Mouseclick(int button, int state, int x, int y);
GLvoid Move(int x, int y);
GLfloat tranformx(int x);
GLfloat tranformy(int y);

struct rect {
	GLfloat x1, x2, y1, y2;
	GLfloat R, G, B;
	bool isClicked = false;
	GLfloat offsetX = 0.0f, offsetY = 0.0f;

};

rect ractangle[MAX_RECT];
int rectCount = 0;
int creatrectCount = 0;

bool rectin = false; //사각형 합치기
bool isoverlap(const rect& a, const rect& b) {
	return !(a.x2 < b.x1 || a.x1 > b.x2 || a.y2 > b.y1 || a.y1 < b.y2);
} // 두 사각형이 겹치는지 확인하는 함수

// 합치기 함수
rect mergeRect(const rect& a, const rect& b) {
	rect r;
	r.x1 = std::min(a.x1, b.x1);
	r.y1 = std::max(a.y1, b.y1);
	r.x2 = std::max(a.x2, b.x2);
	r.y2 = std::min(a.y2, b.y2);
	r.R = (GLclampf)(rand() % 256) / 255.0f;
	r.G = (GLclampf)(rand() % 256) / 255.0f;
	r.B = (GLclampf)(rand() % 256) / 255.0f;
	r.isClicked = false;
	return r;
}

// 분리하는 함수
void splitRect(const rect& a, rect& outo, rect& outt) {
	GLfloat width = a.x2 - a.x1;
	GLfloat height = a.y1 - a.y2;

	float ratio = 0.3f + ((rand() % 41) / 100.0f); // 0.3 ~ 0.7 사이의 비율
	float ratioh = 0.3f + ((rand() % 41) / 100.0f); // 0.3 ~ 0.7 사이의 비율

	GLfloat splitX = a.x1 + width * ratio;
	GLfloat splitY = a.y2 + height * ratioh;

	outo.x1 = a.x1;
	outo.x2 = splitX;
	outo.y1 = a.y1;
	outo.y2 = splitY;
	outo.R = (GLclampf)(rand() % 256) / 255.0f;
	outo.G = (GLclampf)(rand() % 256) / 255.0f;
	outo.B = (GLclampf)(rand() % 256) / 255.0f;
	outo.isClicked = false;

	outt.x1 = splitX + 0.1f;
	outt.x2 = a.x2 + 0.1f;
	outt.y1 = splitY;
	outt.y2 = a.y2;
	outt.R = (GLclampf)(rand() % 256) / 255.0f;
	outt.G = (GLclampf)(rand() % 256) / 255.0f;
	outt.B = (GLclampf)(rand() % 256) / 255.0f;
	outt.isClicked = false;

}


rect creatrect() {
	rect r;
	std::random_device rd;
	std::mt19937 gen(rd());
	std::uniform_real_distribution<GLfloat> dis(-0.9f, 0.9f);
	r.x1 = dis(gen);
	r.y1 = dis(gen);
	r.x2 = r.x1 + 0.1f;
	r.y2 = r.y1 - 0.1f;
	r.R = (GLclampf)(rand() % 256) / 255.0f;
	r.G = (GLclampf)(rand() % 256) / 255.0f;
	r.B = (GLclampf)(rand() % 256) / 255.0f;

	return r;
}

void main(int argc, char** argv) {
	// -- 윈도우 생성하기
	glutInit(&argc, argv);
	glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA);
	glutInitWindowPosition(0, 0);
	glutInitWindowSize(800, 600);
	glutCreateWindow("Example3");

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
	glutMouseFunc(Mouseclick);
	glutMotionFunc(Move);

	glutMainLoop();
}
GLvoid drawScene() {

	glClearColor(1.0f, 1.0f, 1.0f, 1.0f); // r, g, b, a
	glClear(GL_COLOR_BUFFER_BIT);
	// -- 그리기 부분 구현
	// -- 그리기 관련 부분이 여기에 포함
	for (int i = 0; i < rectCount; i++) {
		glColor3f(ractangle[i].R, ractangle[i].G, ractangle[i].B);
		glRectf(ractangle[i].x1, ractangle[i].y1, ractangle[i].x2, ractangle[i].y2);
	}
	

	glutSwapBuffers();
}
GLvoid Reshape(int w, int h) {
	glViewport(0, 0, w, h);
}

GLvoid Keyboard(unsigned char key, int x, int y) {
	switch (key) {
	case 'a':
		if (creatrectCount < 10 && rectCount<MAX_RECT) {
			ractangle[rectCount++] = creatrect();
			creatrectCount++;
		}
		std::cout << "rectCount: " << rectCount << std::endl;
		std::cout << "creatrectCount: " << creatrectCount << std::endl;
		glutPostRedisplay();
		break;
	case'q':
		exit(0);
	}
}

GLvoid Mouseclick(int button, int state, int x, int y) {
	if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
		for (int i = 0; i < rectCount; i++) {
			if (ractangle[i].x1 <= tranformx(x) && tranformx(x) <= ractangle[i].x2 && ractangle[i].y2 <= tranformy(y) && tranformy(y) <= ractangle[i].y1) {
				ractangle[i].isClicked = true;
				ractangle[i].offsetX = tranformx(x) - ractangle[i].x1;
				ractangle[i].offsetY = tranformy(y) - ractangle[i].y1;
				break;
			}
		}
	}
	else if (button == GLUT_LEFT_BUTTON && state == GLUT_UP) {
		int clickedldx = -1;
		for (int i = 0; i < rectCount; i++) {
			if (ractangle[i].isClicked) {
				clickedldx = i;
				ractangle[i].isClicked = false;
				break;
			}
		}
		if (clickedldx != -1) {
			for (int j = 0; j < rectCount; j++) {
				if (j != clickedldx && isoverlap(ractangle[clickedldx], ractangle[j])) {
					rectin = true;
					ractangle[clickedldx] = mergeRect(ractangle[clickedldx], ractangle[j]);
					for (int k = j; k < rectCount - 1; k++) {
						ractangle[k] = ractangle[k + 1];
					}
					rectCount--;
					if (creatrectCount > 0) {
						creatrectCount--;
					}
					std::cout << "rectCount: " << rectCount << std::endl;
					std::cout << "creatrectCount: " << creatrectCount << std::endl;
					rectin = false;
					break;
				}
			}
		}
	}
	else if(button == GLUT_RIGHT_BUTTON && state == GLUT_DOWN) {
		for (int i = 0; i < rectCount; i++) {
			if (ractangle[i].x1 <= tranformx(x) && tranformx(x) <= ractangle[i].x2 && ractangle[i].y2 <= tranformy(y) && tranformy(y) <= ractangle[i].y1) {
				rect outo, outt;
				splitRect(ractangle[i], outo, outt);
				ractangle[i] = outo;
				if (rectCount < MAX_RECT) {
					ractangle[rectCount++] = outt;
				}
				std::cout << "rectCount: " << rectCount << std::endl;
				std::cout << "creatrectCount: " << creatrectCount << std::endl;
				break;
			}
		}
	}
	glutPostRedisplay();
}
GLvoid Move(int x, int y) {
	for (auto& r : ractangle) {
		if (r.isClicked) {
			GLfloat width = r.x2 - r.x1;
			GLfloat height = r.y1 - r.y2;
			r.x1 = tranformx(x) - r.offsetX;
			r.y1 = tranformy(y) - r.offsetY;
			r.x2 = r.x1 + width;
			r.y2 = r.y1 - height;
		}
	}
	glutPostRedisplay();
}

GLfloat tranformx(int x) {
	return ((float)x / (800 / 2)) - 1.0f;
}
GLfloat tranformy(int y) {
	return ((600 - (float)y) / (600 / 2)) - 1.0f;
}