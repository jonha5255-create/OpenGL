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
struct Shape {
	GLuint VAO; // Vertex Array Object
	GLuint VBO; // Vertex Buffer Object
	GLenum primitiveType; // 도형 종류 (예: GL_TRIANGLES, GL_LINES 등)
	int vertexCount; // 정점 개수
	float color[3]; // 도형 색상 (RGB)
	float tx, ty; // 이동 변위
	std::vector<float> vertices; // 정점 데이터
	float centerX, centerY; // 도형의 중심 좌표
};

std::vector<Shape> shapes; // 도형들을 저장할 벡터
char currentShape = 'p'; // 현재 선택된 도형 ('p': 점, 'l': 선, 't': 삼각형, 'r': 사각형)
int selectedShapeIndex = -1; // 선택된 도형의 인덱스 (-1: 선택 없음)
const int MAX_SHAPES = 10; // 최대 도형 개수
bool clicked = true; // 선 그리기용 클릭 여부
float fclickX = 0.0f, fclickY = 0.0f; // 선 그리기용 첫 번째 클릭 위치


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
//--- 필요한변수선언
GLvoid keyboard(unsigned char key, int x, int y);
void Mouse(int button, int state, int x, int y);

void createShape(float x, float y);
void createLine(float x1, float y1, float x2, float y2);
void moveShape(int index, float dx, float dy);
void clearAllShapes();
int findposition(float x, float y);
float screenX(int x);
float screenY(int y);
void setupShape(Shape& shape);
float DistanceShape(float x1, float y1, float x2, float y2);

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
	glutCreateWindow("Example 8");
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
	GLchar* errorLog = NULL;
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
	//--- 만들어진세이더프로그램사용하기
   //--- 여러 개의세이더프로그램만들수있고, 그중한개의프로그램을사용하려면
   //--- glUseProgram 함수를 호출하여사용할특정프로그램을지정한다.
	//--- 사용하기직전에호출할수있다.
}
// 유니폼 함수는 선언을 해야 에러가 안뜬다.

GLvoid drawScene()
{
	//--- 콜백 함수: 그리기콜백함수
	GLfloat rColor, gColor, bColor;
	rColor = gColor = 0.7;
	bColor = 0.8;
	glClearColor(rColor, gColor, bColor, 1.0f);
	glClear(GL_COLOR_BUFFER_BIT);
	glUseProgram(shaderProgramID);
	// 도형 그리기
	for (const auto& shape : shapes) {
		GLint vColorLocation = glGetUniformLocation(shaderProgramID, "vColor");
		GLint vOffsetLocation = glGetUniformLocation(shaderProgramID, "vOffset");

		// 각 도형의 색상과 이동량(offset)을 셰이더로 전달
		glUniform3fv(vColorLocation, 1, shape.color);
		glUniform2f(vOffsetLocation, shape.tx, shape.ty);

		glBindVertexArray(shape.VAO);
		

		if (shape.primitiveType == GL_POINTS) {
			glPointSize(10.0f); // 점 크기 설정
		}

		glDrawArrays(shape.primitiveType, 0, shape.vertexCount);
	}

	glBindVertexArray(0);
	glutSwapBuffers();
}
//--- 다시그리기콜백함수
GLvoid Reshape(int w, int h)
{
	glViewport(0, 0, w, h);
	//--- 배경색을파랑색으로설정
	width = w;
	height = h;
   //--- 렌더링하기: 0번인덱스에서1개의버텍스를사용하여점그리기
   // 화면에출력하기
   //--- 콜백 함수: 다시 그리기 콜백 함수
}


GLvoid keyboard(unsigned char key, int x, int y)
{
	switch (key) {
	case 'p':
		currentShape = 'p'; // 점
		clicked = true; // 점 그리기용 클릭 초기화
		std::cout << "점" << std::endl;
		break;
	case 'I':
		currentShape = 'I'; // 선
		clicked = true; // 선 그리기용 클릭 초기화
		std::cout << "선" << std::endl;
		break;
	case 't':
		currentShape = 't'; // 삼각형
		clicked = true; // 도형 그리기용 클릭 초기화
		std::cout << "삼각형" << std::endl;
		break;
	case 'r':
		currentShape = 'r'; // 사각형
		clicked = true; // 도형 그리기용 클릭 초기화
		std::cout << "사각형" << std::endl;
		break;
	case 'w':
		if (selectedShapeIndex >= 0) {
			moveShape(selectedShapeIndex, 0.0f, 0.1f);
			glutPostRedisplay();
		}
		break;
	case 's':
		if (selectedShapeIndex >= 0) {
			moveShape(selectedShapeIndex, 0.0f, -0.1f);
			glutPostRedisplay();
		}
		break;
	case'a':
		if (selectedShapeIndex >= 0) {
			moveShape(selectedShapeIndex, -0.1f, 0.0f);
			glutPostRedisplay();
		}
		break;
	case'd':
		if (selectedShapeIndex >= 0) {
			moveShape(selectedShapeIndex, 0.1f, 0.0f);
			glutPostRedisplay();
		}
		break;
	case 'i': //좌상
		if (selectedShapeIndex >= 0) {
			moveShape(selectedShapeIndex, -0.1f, 0.1f);
			glutPostRedisplay();
		}
		break;
	case 'k': //좌하
		if (selectedShapeIndex >= 0) {
			moveShape(selectedShapeIndex, -0.1f, -0.1f);
			glutPostRedisplay();
		}
		break;
	case 'j': //우하
		if (selectedShapeIndex >= 0) {
			moveShape(selectedShapeIndex, 0.1f, -0.1f);
			glutPostRedisplay();
		}
		break;
	case 'l': //우상
		if (selectedShapeIndex >= 0) {
			moveShape(selectedShapeIndex, 0.1f, 0.1f);
			glutPostRedisplay();
		}
		break;
	case 'c':
		clearAllShapes();
		selectedShapeIndex = -1;
		glutPostRedisplay();
		std::cout << "모든 도형 삭제" << std::endl;
		break;
	case 'q':
		exit(0);
		break;
	}
	
}

void Mouse(int button, int state, int x, int y)
{
	if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN)
	{
		float sx = screenX(x);
		float sy = screenY(y);

		if (currentShape != 'I' || !clicked) {
			int clickedIndex = findposition(sx, sy);
			if (clickedIndex >= 0) {
				selectedShapeIndex = clickedIndex;
				std::cout << "도형 선택됨: 인덱스 " << selectedShapeIndex << std::endl;
				return;
			}
		}

		if (shapes.size() < MAX_SHAPES) {
			if (currentShape == 'I') {
				if (clicked) {
					fclickX = sx;
					fclickY = sy;
					clicked = false;

				}
				else {
					createLine(fclickX, fclickY, sx, sy);
					clicked = true;
					glutPostRedisplay();
				}
			}
			else {
				createShape(sx, sy);
				glutPostRedisplay();
			}
		}
		else {
			std::cout << "최대 도형 개수에 도달했습니다." << std::endl;
		}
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

float DistanceShape(float x1, float y1, float x2, float y2)
{
	float dx = x1 - x2;
	float dy = y1 - y2;
	return dx * dx + dy * dy;
}

// 지정된 위치에 도형 생성
void createShape(float x, float y)
{
	Shape newShape;
	newShape.centerX = x;
	newShape.centerY = y;
	newShape.tx = 0.0f;
	newShape.ty = 0.0f;

	// 랜덤 색상 생성
	newShape.color[0] = (float)rand() / RAND_MAX;
	newShape.color[1] = (float)rand() / RAND_MAX;
	newShape.color[2] = (float)rand() / RAND_MAX;

	switch (currentShape) {
	case 'p': // 점 (작은 삼각형으로 표현)
		newShape.primitiveType = GL_TRIANGLES;
		newShape.vertexCount = 3;
		newShape.vertices = {
			x, y + 0.02f, 0.0f,          // 위
			x - 0.02f, y - 0.02f, 0.0f,  // 좌하
			x + 0.02f, y - 0.02f, 0.0f   // 우하
		};
		break;

	case 't': // 삼각형
		newShape.primitiveType = GL_TRIANGLES;
		newShape.vertexCount = 3;
		newShape.vertices = {
			x, y + 0.1f, 0.0f,           // 위
			x - 0.1f, y - 0.1f, 0.0f,    // 좌하
			x + 0.1f, y - 0.1f, 0.0f     // 우하
		};
		break;

	case 'r': // 사각형 (삼각형 2개)
		newShape.primitiveType = GL_TRIANGLES;
		newShape.vertexCount = 6;
		newShape.vertices = {
			// 첫 번째 삼각형
			x - 0.1f, y + 0.1f, 0.0f,    // 좌상
			x - 0.1f, y - 0.1f, 0.0f,    // 좌하
			x + 0.1f, y - 0.1f, 0.0f,    // 우하

			// 두 번째 삼각형
			x - 0.1f, y + 0.1f, 0.0f,    // 좌상
			x + 0.1f, y - 0.1f, 0.0f,    // 우하
			x + 0.1f, y + 0.1f, 0.0f     // 우상
		};
		break;
	}

	setupShape(newShape);
	shapes.push_back(newShape);

	std::cout << "도형이 생성되었습니다. (총 " << shapes.size() << "개)" << std::endl;
}

// 선 생성 (두 점 사이)
void createLine(float x1, float y1, float x2, float y2)
{
	Shape newShape;
	newShape.centerX = (x1 + x2) / 2.0f; // 중점
	newShape.centerY = (y1 + y2) / 2.0f;
	newShape.tx = 0.0f;
	newShape.ty = 0.0f;

	// 랜덤 색상 생성
	newShape.color[0] = (float)rand() / RAND_MAX;
	newShape.color[1] = (float)rand() / RAND_MAX;
	newShape.color[2] = (float)rand() / RAND_MAX;

	newShape.primitiveType = GL_LINES;
	newShape.vertexCount = 2;
	newShape.vertices = {
		x1, y1, 0.0f,
		x2, y2, 0.0f
	};

	setupShape(newShape);
	shapes.push_back(newShape);

	std::cout << "선이 생성되었습니다. (총 " << shapes.size() << "개)" << std::endl;
}

// 도형의 VAO, VBO 설정
void setupShape(Shape& shape)
{
	glGenVertexArrays(1, &shape.VAO);
	glGenBuffers(1, &shape.VBO);

	glBindVertexArray(shape.VAO);
	glBindBuffer(GL_ARRAY_BUFFER, shape.VBO);
	glBufferData(GL_ARRAY_BUFFER, shape.vertices.size() * sizeof(float), shape.vertices.data(), GL_STATIC_DRAW);

	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);

	glBindVertexArray(0);
}

// 도형 이동
void moveShape(int shapeIndex, float dx, float dy)
{
	if (shapeIndex < 0 || shapeIndex >= (int)shapes.size()) return;

	Shape& shape = shapes[shapeIndex];
	shape.tx += dx;
	shape.ty += dy;
	shape.centerX += dx;
	shape.centerY += dy;

	// 정점 데이터 업데이트
	for (int i = 0; i < (int)shape.vertices.size(); i += 3) {
		shape.vertices[i] += dx;     // x 좌표
		shape.vertices[i + 1] += dy; // y 좌표
	}

	// VBO 업데이트
	glBindBuffer(GL_ARRAY_BUFFER, shape.VBO);
	glBufferSubData(GL_ARRAY_BUFFER, 0, shape.vertices.size() * sizeof(float), shape.vertices.data());
	glBindBuffer(GL_ARRAY_BUFFER, 0);
}

// 지정된 위치에 있는 도형 찾기 (cmath 없이 구현)
int findposition(float x, float y)
{
	const float SELECT_THRESHOLD_SQUARED = 0.0225f; // 0.15 * 0.15 = 0.0225

	for (int i = (int)shapes.size() - 1; i >= 0; i--) { // 뒤에서부터 검색 (최근 그린 것 우선)
		const Shape& shape = shapes[i];
		float distanceSquared = DistanceShape(x, y, shape.centerX, shape.centerY);

		if (distanceSquared < SELECT_THRESHOLD_SQUARED) { // 제곱된 거리로 비교
			return i;
		}
	}
	return -1;
}

// 모든 도형 삭제
void clearAllShapes()
{
	for (auto& shape : shapes) {
		glDeleteVertexArrays(1, &shape.VAO);
		glDeleteBuffers(1, &shape.VBO);
	}
	shapes.clear();
}