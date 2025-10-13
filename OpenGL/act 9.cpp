#define _CRT_SECURE_NO_WARNINGS 
#include <stdlib.h>
#include <stdio.h>
#include <iostream>
#include <string>
#include <time.h> //랜덤함수
#include <algorithm>
#include <vector>

#include <gl/glew.h>
#include <gl/freeglut.h>
#include <gl/freeglut_ext.h>

// 도형 정보용 구조체
struct Triangle {
	GLuint VAO; // Vertex Array Object
	GLuint VBO; // Vertex Buffer Object
	float color[3]; // 도형 색상 (RGB)
	float centerX, centerY; // 도형의 중심 좌표
	float size; // 삼각형 크기
	std::vector<float> vertices; // 정점 데이터
	int quadrant; // 사분면 (1, 2, 3, 4)
};

// 사분면별 삼각형 저장
std::vector<Triangle> triangles[4]; // 각 사분면별 삼각형들 (0=1사분면, 1=2사분면, 2=3사분면, 3=4사분면)
bool drawFilled = true; // true: 면으로 그리기, false: 선으로 그리기

char* filetobuf(const char* file)
{
	FILE* fptr;
	long length;
	char* buf;
	fptr = fopen(file, "rb");
	if (!fptr)
		return NULL;
	fseek(fptr, 0, SEEK_END);
	length = ftell(fptr);
	buf = (char*)malloc(length + 1);
	fseek(fptr, 0, SEEK_SET);
	fread(buf, length, 1, fptr);
	fclose(fptr);
	buf[length] = 0;
	return buf;
	//--- 프로그램맨앞에선언할것
	// Open file for reading 
	// Return NULL on failure 
	// Seek to the end of the file 
	// Find out how many bytes into the file we are 
	// Allocate a buffer for the entire length of the file and a null terminator 
	// Go back to the beginning of the file 
	// Read the contents of the file in to the buffer 
	// Close the file 
	// Null terminator 
	// Return the buffer 
}




void make_vertexShaders();
void make_fragmentShaders();
GLuint make_shaderProgram();
GLvoid drawScene();
GLvoid Reshape(int w, int h);
GLvoid keyboard(unsigned char key, int x, int y);
void Mouse(int button, int state, int x, int y);

// 새로운 함수들
void createInitialTriangles();
void createTriangle(float x, float y, int quad);
int getQuadrant(float x, float y);
float screenX(int x);
float screenY(int y);
void setupTriangle(Triangle& tri);
void clearAllTriangles();
void generateRandomColor(float color[3]);
float getRandomSize();

GLint width, height;
GLuint shaderProgramID; //--- 세이더 프로그램 이름
GLuint vertexShader;    //--- 버텍스세이더객체
GLuint fragmentShader;





void main(int argc, char** argv)
//--- 윈도우출력하고콜백함수설정
{
	width = 500;
	height = 500;
	//--- 윈도우생성하기
	glutInit(&argc, argv);
	glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA);
	glutInitWindowPosition(100, 100);
	glutInitWindowSize(width, height);
	glutCreateWindow("Example 9");
	//--- GLEW 초기화하기
	glewExperimental = GL_TRUE;
	glewInit();
	//--- 세이더읽어와서세이더프로그램만들기: 사용자정의함수호출
	make_vertexShaders();
	//--- 버텍스세이더만들기
	make_fragmentShaders();
	//--- 프래그먼트세이더만들기
	shaderProgramID = make_shaderProgram();
	//--- 세이더프로그램만들기
	glutDisplayFunc(drawScene);
	glutReshapeFunc(Reshape);
	glutKeyboardFunc(keyboard);
	glutMouseFunc(Mouse);

	//랜덤 시드 초기화
	srand((unsigned int)time(NULL));
	
	// 초기 삼각형들 생성
	createInitialTriangles();

	glutMainLoop();
}

void make_vertexShaders()
{
	GLchar* vertexSource;
	//--- 버텍스세이더읽어저장하고컴파일하기
	//--- filetobuf: 사용자정의 함수로 텍스트를읽어서문자열에저장하는함수
	vertexSource = filetobuf("vertex.glsl");

	vertexShader = glCreateShader(GL_VERTEX_SHADER);
	glShaderSource(vertexShader, 1, &vertexSource, NULL);
	glCompileShader(vertexShader);
	GLint result;
	GLchar errorLog[512];
	glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &result);
	if (!result)
	{
		glGetShaderInfoLog(vertexShader, 512, NULL, errorLog);
		std::cerr << "ERROR: vertex shader 컴파일 실패\n" << errorLog << std::endl;
		return;

	}
}
//--- 프래그먼트세이더객체만들기
void make_fragmentShaders()
{
	GLchar* fragmentSource;
	//--- 프래그먼트세이더읽어저장하고컴파일하기
	fragmentSource = filetobuf("fragment.glsl");    // 프래그세이더 읽어오기

	fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
	glShaderSource(fragmentShader, 1, &fragmentSource, NULL);
	glCompileShader(fragmentShader);
	GLint result;
	GLchar errorLog[512];
	glGetShaderiv(fragmentShader, GL_COMPILE_STATUS, &result);
	if (!result)
	{
		glGetShaderInfoLog(fragmentShader, 512, NULL, errorLog);
		std::cerr << "ERROR: frag_shader 컴파일 실패\n" << errorLog << std::endl;
		return;
	}
}

GLuint make_shaderProgram()
{
	GLint result;
	GLchar errorLog[512];
	GLuint shaderID;
	shaderID = glCreateProgram();
	glAttachShader(shaderID, vertexShader);
	glAttachShader(shaderID, fragmentShader);
	glLinkProgram(shaderID);
	glDeleteShader(vertexShader);
	glDeleteShader(fragmentShader);
	glGetProgramiv(shaderID, GL_LINK_STATUS, &result);
	if (!result) {
		glGetProgramInfoLog(shaderID, 512, NULL, errorLog);
		//--- 세이더프로그램만들기
	   //--- 세이더프로그램에버텍스세이더붙이기
	   //--- 세이더프로그램에프래그먼트세이더붙이기
	   //--- 세이더프로그램링크하기
	   //--- 세이더객체를세이더프로그램에링크했음으로,세이더객체자체는삭제가능
	   // ---세이더가 잘연결되었는지체크하기
		std::cerr << "ERROR: shader program 연결 실패\n" << errorLog << std::endl;
		return false;
	}
	glUseProgram(shaderID);
	return shaderID;
}

GLvoid drawScene()
{
	// 배경색 설정
	glClearColor(0.9f, 0.9f, 0.9f, 1.0f);
	glClear(GL_COLOR_BUFFER_BIT);
	

	// 축 그리기를 위해 셰이더 프로그램 비활성화
	glUseProgram(0);

	// x, y 축 그리기 (항상 검은색으로 고정)
	glLineWidth(3.0f); // 축을 더 굵게 표시
	glColor3f(0.0f, 0.0f, 0.0f); // 검은색 고정
	
	// x, y 축 그리기
	glLineWidth(2.0f);
	
	// x축 (수평선)
	glBegin(GL_LINES);
	glVertex2f(-1.0f, 0.0f);
	glVertex2f(1.0f, 0.0f);
	glEnd();
	
	// y축 (수직선)
	glBegin(GL_LINES);
	glVertex2f(0.0f, -1.0f);
	glVertex2f(0.0f, 1.0f);
	glEnd();

	glUseProgram(shaderProgramID);

	// 삼각형들 그리기
	for (int quad = 0; quad < 4; quad++) {
		for (const auto& tri : triangles[quad]) {
			GLint vColorLocation = glGetUniformLocation(shaderProgramID, "vColor");
			if (vColorLocation != -1) {
				glUniform3fv(vColorLocation, 1, tri.color);
			}

			glBindVertexArray(tri.VAO);
			
			if (drawFilled) {
				glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
			} else {
				glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
				glLineWidth(2.0f);
			}
			
			glDrawArrays(GL_TRIANGLES, 0, 3);
		}
	}

	glBindVertexArray(0);
	glutSwapBuffers();
}
//--- 다시그리기콜백함수
GLvoid Reshape(int w, int h)
{
	glViewport(0, 0, w, h);
	width = w;
	height = h;
}

GLvoid keyboard(unsigned char key, int x, int y)
{
	switch (key) {
	case 'a':
	case 'A':
		drawFilled = true;
		std::cout << "면으로 그리기 모드" << std::endl;
		glutPostRedisplay();
		break;
	case 'b':
	case 'B':
		drawFilled = false;
		std::cout << "선으로 그리기 모드" << std::endl;
		glutPostRedisplay();
		break;
	case 'c':
	case 'C':
		clearAllTriangles();
		createInitialTriangles();
		std::cout << "모든 도형이 삭제되고 새롭게 그려졌습니다." << std::endl;
		glutPostRedisplay();
		break;
	case 'q':
	case 'Q':
		std::cout << "프로그램을 종료합니다." << std::endl;
		exit(0);
		break;
	}
}

void Mouse(int button, int state, int x, int y)
{
	if (state == GLUT_DOWN)
	{
		float ndcX = screenX(x);
		float ndcY = screenY(y);
		int quad = getQuadrant(ndcX, ndcY);
		
		if (button == GLUT_LEFT_BUTTON) {
			// 기존 삼각형의 VAO, VBO 메모리 해제
			for (auto& tri : triangles[quad]) {
				glDeleteVertexArrays(1, &tri.VAO);
				glDeleteBuffers(1, &tri.VBO);
			}
			triangles[quad].clear();
			createTriangle(ndcX, ndcY, quad);
			std::cout << "사분면 " << (quad + 1) << "의 삼각형이 교체되었습니다." << std::endl;
		}
		else if (button == GLUT_RIGHT_BUTTON) {
			// 오른쪽 마우스: 최대 4개까지 추가
			if (triangles[quad].size() < 4) {
				createTriangle(ndcX, ndcY, quad);
				std::cout << "사분면 " << (quad + 1) << "에 삼각형이 추가되었습니다. (총 " << triangles[quad].size() << "개)" << std::endl;
			}
			else {
				std::cout << "사분면 " << (quad + 1) << "은 최대 개수에 도달했습니다." << std::endl;
			}
		}
		
		glutPostRedisplay();
	}
}

// 화면 좌표를 NDC로 변환
float screenX(int x)
{
	return (2.0f * x / width) - 1.0f;
}

float screenY(int y)
{
	return 1.0f - (2.0f * y / height);
}

// 사분면 결정 (1: 오른쪽 위, 2: 왼쪽 위, 3: 왼쪽 아래, 4: 오른쪽 아래)
int getQuadrant(float x, float y)
{
	if (x >= 0 && y >= 0) return 0; // 1사분면 (배열 인덱스 0)
	if (x < 0 && y >= 0) return 1;  // 2사분면 (배열 인덱스 1)
	if (x < 0 && y < 0) return 2;   // 3사분면 (배열 인덱스 2)
	return 3;                       // 4사분면 (배열 인덱스 3)
}

// 랜덤 색상 생성
void generateRandomColor(float color[3])
{
	color[0] = (float)rand() / RAND_MAX; // Red
	color[1] = (float)rand() / RAND_MAX; // Green  
	color[2] = (float)rand() / RAND_MAX; // Blue
}

// 랜덤 크기 생성
float getRandomSize()
{
	return 0.05f + ((float)rand() / RAND_MAX) * 0.15f; // 0.05 ~ 0.2 범위
}

// 삼각형 생성
void createTriangle(float x, float y, int quad)
{
	Triangle newTriangle;
	newTriangle.centerX = x;
	newTriangle.centerY = y;
	newTriangle.quadrant = quad;
	newTriangle.size = getRandomSize();
	
	// 랜덤 색상 설정
	generateRandomColor(newTriangle.color);
	
	// 이등변삼각형 정점 생성 (위쪽이 뾰족한 형태)
	float halfBase = newTriangle.size * 0.5f; // 밑변의 절반
	float height = newTriangle.size;
	
	newTriangle.vertices = {
		// 위쪽 꼭짓점
		x, y + height * 0.9f, 0.0f,
		// 왼쪽 아래 꼭짓점  
		x - halfBase, y - height * 0.3f, 0.0f,
		// 오른쪽 아래 꼭짓점
		x + halfBase, y - height * 0.3f, 0.0f
	};
	
	setupTriangle(newTriangle);
	triangles[quad].push_back(newTriangle);
}

// 삼각형의 VAO, VBO 설정
void setupTriangle(Triangle& tri)
{
	glGenVertexArrays(1, &tri.VAO);
	glGenBuffers(1, &tri.VBO);
	
	glBindVertexArray(tri.VAO);
	glBindBuffer(GL_ARRAY_BUFFER, tri.VBO);
	glBufferData(GL_ARRAY_BUFFER, tri.vertices.size() * sizeof(float), tri.vertices.data(), GL_STATIC_DRAW);
	
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);
	
	glBindVertexArray(0);
}

// 초기 삼각형들 생성 (각 사분면에 하나씩)
void createInitialTriangles()
{
	// 1사분면 (오른쪽 위)
	createTriangle(0.5f, 0.5f, 0);
	
	// 2사분면 (왼쪽 위)  
	createTriangle(-0.5f, 0.5f, 1);
	
	// 3사분면 (왼쪽 아래)
	createTriangle(-0.5f, -0.5f, 2);
	
	// 4사분면 (오른쪽 아래)
	createTriangle(0.5f, -0.5f, 3);
	
	std::cout << "초기 삼각형들이 각 사분면에 생성되었습니다." << std::endl;
}

// 모든 삼각형 삭제
void clearAllTriangles()
{
	for (int quad = 0; quad < 4; quad++) {
		for (auto& tri : triangles[quad]) {
			glDeleteVertexArrays(1, &tri.VAO);
			glDeleteBuffers(1, &tri.VBO);
		}
		triangles[quad].clear();
	}
}	