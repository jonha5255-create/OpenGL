#define _CRT_SECURE_NO_WARNINGS 
#include <stdlib.h>
#include <stdio.h>
#include <iostream>
#include <string>
#include <time.h> //랜덤함수
#include <algorithm>
#include <vector>
#include <math.h>

#include <gl/glew.h>
#include <gl/freeglut.h>
#include <gl/freeglut_ext.h>

#define M_PI 3.14159265358979323846

struct Point {
	float x, y;
	Point(float x = 0, float y = 0) : x(x), y(y) {}
};

//스파이럴 구조체
struct Spiral {
	Point center;               // 중심점
	std::vector<Point> points;  // 스파이럴을 구성하는 모든 점들
	bool clockwise;             // 시계방향(true) / 반시계방향(false)
	bool isComplete;            // 애니메이션 완료 여부
	int currentPointIndex;      // 현재 그려진 점의 인덱스 (애니메이션용)
	float r, g, b;             // 스파이럴 색상 (RGB)
};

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
GLvoid Mouse(int button, int state, int x, int y);      // 마우스 콜백 함수
GLvoid Keyboard(unsigned char key, int x, int y);       // 키보드 콜백 함수
GLvoid Timer(int value);                                // 타이머 콜백 함수 (애니메이션용)
void generateSpiral(Point center, bool clockwise);      // 스파이럴 생성 함수
void drawSpirals();                                     // 스파이럴 그리기 함수
void clearAll();                                        // 모든 스파이럴 삭제 함수
Point screenToOpenGL(int x, int y);
GLfloat transformx(int x);
GLfloat transformy(int y);

GLint width, height;
GLuint shaderProgramID; //--- 세이더 프로그램 이름
GLuint vertexShader;    //--- 버텍스세이더객체
GLuint fragmentShader;
GLuint VAO, VBO;

//스파이럴 전역 변수
std::vector<Spiral> spirals;
bool drawPoint = true;
int SpiraltoCreate = 1;
float bgR = 0.7f, bgG = 0.7f, bgB = 0.8f;
bool animating = false;




void main(int argc, char** argv)
//--- 윈도우출력하고콜백함수설정
{
	width = 600;
	height = 600;
	//--- 윈도우생성하기
	glutInit(&argc, argv);
	glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA);
	glutInitWindowPosition(100, 100);
	glutInitWindowSize(width, height);
	glutCreateWindow("Example 11");
	//--- GLEW 초기화하기
	glewExperimental = GL_TRUE;
	glewInit();
	//--- 세이더읽어와서세이더프로그램만들기: 사용자정의함수호출
	make_vertexShaders();
	make_fragmentShaders();
	shaderProgramID = make_shaderProgram();
	// VAO, VBO 생성
	glGenVertexArrays(1, &VAO);
	glGenBuffers(1, &VBO);

	//--- 세이더프로그램만들기
	glutDisplayFunc(drawScene);
	glutReshapeFunc(Reshape);
	glutMouseFunc(Mouse);
	glutKeyboardFunc(Keyboard);         // 키보드 콜백 등록
	glutTimerFunc(50, Timer, 0);        // 타이머 콜백 등록 (50ms마다)

	// 점 크기 설정 활성화
	glEnable(GL_PROGRAM_POINT_SIZE);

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

// 수정된 스파이럴 생성 함수 - 연결점을 정확하게 계산
void generateSpiral(Point center, bool clockwise) {
	Spiral newSpiral;
	newSpiral.center = center;
	newSpiral.clockwise = clockwise;
	newSpiral.isComplete = false;
	newSpiral.currentPointIndex = 0;

	// 스파이럴 색상 설정
	newSpiral.r = 1.0f; // 흰색
	newSpiral.g = 1.0f;
	newSpiral.b = 1.0f;

	// 스파이럴 매개변수
	float maxRadius = 0.3f;           // 최대 반지름
	float radiusStep = 0.005f;        // 반지름 증가량
	float angleStep = 0.2f;           // 각도 증가량
	float currentRadius = 0.01f;      // 시작 반지름
	float currentAngle = 0.0f;        // 시작 각도

	// 방향 설정 (시계방향 또는 반시계방향)
	float direction = clockwise ? -1.0f : 1.0f;

	// 스파이럴 점들 생성
	while (currentRadius <= maxRadius) {
		float x = center.x + currentRadius * cos(currentAngle);
		float y = center.y + currentRadius * sin(currentAngle);

		// 화면 범위 체크
		if (x >= -1.0f && x <= 1.0f && y >= -1.0f && y <= 1.0f) {
			newSpiral.points.push_back(Point(x, y));
		}

		// 각도와 반지름 업데이트
		currentAngle += angleStep * direction;
		currentRadius += radiusStep;
	}

	spirals.push_back(newSpiral);

}

// 스파이럴 그리기 함수
void drawSpirals() {
	glBindVertexArray(VAO);

	for (auto& spiral : spirals) {
		if (spiral.points.empty()) continue;

		// 스파이럴 색상을 셰이더에 전달
		GLint colorLocation = glGetUniformLocation(shaderProgramID, "vColor");
		glUniform3f(colorLocation, spiral.r, spiral.g, spiral.b);

		// 애니메이션: 현재까지 그려져야 할 점의 개수
		int pointsToDraw = spiral.isComplete ? spiral.points.size() : spiral.currentPointIndex + 1;

		if (pointsToDraw > 0) {
			// 버퍼에 업로드할 데이터 준비
			std::vector<float> vertices;
			for (int i = 0; i < pointsToDraw; i++) {
				vertices.push_back(spiral.points[i].x);
				vertices.push_back(spiral.points[i].y);
				vertices.push_back(0.0f);
			}

			// 버퍼에 데이터 업로드
			glBindBuffer(GL_ARRAY_BUFFER, VBO);
			glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(), GL_DYNAMIC_DRAW);

			// 버텍스 속성 설정
			glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
			glEnableVertexAttribArray(0);

			// 점 또는 선으로 그리기
			if (drawPoint) {
				glPointSize(5.0f);
				glDrawArrays(GL_POINTS, 0, pointsToDraw);
			}
			else {
				glDrawArrays(GL_LINE_STRIP, 0, pointsToDraw);
			}
		}
	}

	glBindVertexArray(0);
}

GLvoid drawScene()
{
	//--- 콜백 함수: 그리기콜백함수
	glClearColor(bgR, bgG, bgB, 1.0f);
	glClear(GL_COLOR_BUFFER_BIT);
	glUseProgram(shaderProgramID);

	// 스파이럴들 그리기
	drawSpirals();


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

GLfloat transformx(int x) {
	return ((float)x / (width / 2.0f)) - 1.0f; 
}
GLfloat transformy(int y) {
	return ((height - (float)y) / (height / 2.0f)) - 1.0f;
}

// screenToOpenGL 함수를 transformx/y로 대체
Point screenToOpenGL(int x, int y) {
	return Point(transformx(x), transformy(y));
}

// 마우스 클릭 이벤트 처리
GLvoid Mouse(int button, int state, int x, int y) {
	if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
		// 배경색을 랜덤하게 변경
		bgR = (float)rand() / RAND_MAX;
		bgG = (float)rand() / RAND_MAX;
		bgB = (float)rand() / RAND_MAX;

		// 설정된 개수만큼 스파이럴 생성
		for (int i = 0; i < SpiraltoCreate; i++) {
			Point center;
			if (i == 0) {
				// 첫 번째 스파이럴은 마우스 클릭 위치에 생성
				center = screenToOpenGL(x, y);  // transformx/y 함수 사용
			}
			else {
				// 나머지 스파이럴들은 랜덤 위치에 생성
				center.x = -0.8f + 1.6f * (float)rand() / RAND_MAX;
				center.y = -0.8f + 1.6f * (float)rand() / RAND_MAX;
			}

			// 시계방향/반시계방향 랜덤 선택
			bool clockwise = rand() % 2 == 0;
			generateSpiral(center, clockwise);
		}

		// 애니메이션 시작
		animating = true;
		glutPostRedisplay();

		std::cout << "스파이럴 " << SpiraltoCreate << "개 생성!" << std::endl;
	}
}

// 키보드 입력 이벤트 처리
GLvoid Keyboard(unsigned char key, int x, int y) {
	switch (key) {
	case 'p': case 'P':
		drawPoint = true;
		std::cout << "점으로 그리기 모드" << std::endl;
		break;
	case 'l': case 'L':
		drawPoint = false;
		std::cout << "선으로 그리기 모드" << std::endl;
		break;
	case '1':
		SpiraltoCreate = 1;
		std::cout << "스파이럴 1개씩 생성 모드" << std::endl;
		break;
	case '2':
		SpiraltoCreate = 2;
		std::cout << "스파이럴 2개씩 생성 모드" << std::endl;
		break;
	case '3':
		SpiraltoCreate = 3;
		std::cout << "스파이럴 3개씩 생성 모드" << std::endl;
		break;
	case '4':
		SpiraltoCreate = 4;
		std::cout << "스파이럴 4개씩 생성 모드" << std::endl;
		break;
	case '5':
		SpiraltoCreate = 5;
		std::cout << "스파이럴 5개씩 생성 모드" << std::endl;
		break;
	case 'c':
		clearAll();
		std::cout << "화면 리셋 완료" << std::endl;
		break;
	case 'q':
		std::cout << "프로그램을 종료합니다." << std::endl;
		exit(0);
		break;
	}
	glutPostRedisplay();
}

// 타이머 콜백 함수 - 애니메이션 처리
GLvoid Timer(int value) {
	if (animating) {
		bool allComplete = true;

		// 모든 스파이럴의 애니메이션 상태 업데이트
		for (auto& spiral : spirals) {
			if (!spiral.isComplete) {
				spiral.currentPointIndex++;
				if (spiral.currentPointIndex >= spiral.points.size()) {
					spiral.isComplete = true;
				}
				else {
					allComplete = false;
				}
			}
		}

		// 모든 애니메이션 완료 시 애니메이션 중지
		if (allComplete) {
			animating = false;
		}

		glutPostRedisplay();
	}

	glutTimerFunc(50, Timer, 0); // 다음 타이머 설정
}

// 모든 스파이럴 삭제 및 초기화
void clearAll() {
	spirals.clear();
	animating = false;
	bgR = 0.7f; bgG = 0.7f; bgB = 0.8f;
	glutPostRedisplay();
}