#define _CRT_SECURE_NO_WARNINGS 
#include <stdlib.h>
#include <stdio.h>
#include <iostream>
#include <string>
#include <time.h> //랜덤함수
#include <algorithm>
#include <vector>
#include <cmath>

#include <gl/glew.h>
#include <gl/freeglut.h>
#include <gl/freeglut_ext.h>

// π 값을 직접 정의
const float PI = 3.14159265358979323846f;

// 도형 정보용 구조체
struct Triangle {
	GLuint VAO; // Vertex Array Object
	GLuint VBO; // Vertex Buffer Object
	float color[3]; // 도형 색상 (RGB)
	float centerX, centerY; // 도형의 중심 좌표
	float size; // 삼각형 크기 (일정한 값)
	std::vector<float> vertices; // 정점 데이터
	
	// 움직임 관련 변수들 (bool로 타입 관리)
	bool isBouncing;     // 1키: 튕기기 움직임
	bool isZigzag;       // 2키: 지그재그 움직임
	bool isSquareSpiral; // 3키: 사각 스파이럴 움직임
	bool isCircleSpiral; // 4키: 원 스파이럴 움직임
	bool isMoving;       // 움직임 활성화 상태
	
	float velocityX, velocityY; // 속도
	float angle; // 각도 (라디안)
	float spiralRadius; // 나선 반지름
	int zigzagDirection; // 지그재그 방향 (1 또는 -1)
	float spiralCenterX, spiralCenterY; // 나선의 중심점
	float speed; // 기본 속도
	int moved; //사각스파이럴 방향 설정용
	float boradL, boradR, boradU, boradD;//각 도형의 개인 경계선
};

// 모든 삼각형을 하나의 벡터로 관리
std::vector<Triangle> triangles;
bool drawFilled = true; // true: 면으로 그리기, false: 선으로 그리기

// 현재 활성화된 움직임 타입을 추적하는 변수 추가
int currentMovementType = 0;

const float TRIANGLE_SIZE = 0.15f; // 일정한 삼각형 크기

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
}

void make_vertexShaders();
void make_fragmentShaders();
GLuint make_shaderProgram();
GLvoid drawScene();
GLvoid Reshape(int w, int h);
GLvoid keyboard(unsigned char key, int x, int y);
void Mouse(int button, int state, int x, int y);
void Timer(int value);
		
// 새로운 함수들
void createInitialTriangles();
void createTriangle(float x, float y);
float screenX(int x);
float screenY(int y);
void setupTriangle(Triangle& tri);
void clearAllTriangles();
void generateRandomColor(float color[3]);
void updateTriangles();
void updateBounceMovement(Triangle& tri);
void updateZigzagMovement(Triangle& tri);
void updateSquareSpiralMovement(Triangle& tri);
void updateCircleSpiralMovement(Triangle& tri);
void updateTriangleVertices(Triangle& tri);
void setMovementType(Triangle& tri, bool bounce, bool zigzag, bool squareSpiral, bool circleSpiral);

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
	glutCreateWindow("Triangle Movement");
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
	glutTimerFunc(16, Timer, 0); // 60 FPS

	//랜덤 시드 초기화
	srand((unsigned int)time(NULL));

	// 초기 삼각형들 생성
	createInitialTriangles();

	glutMainLoop();
}

void make_vertexShaders()
{
	GLchar* vertexSource;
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

void make_fragmentShaders()
{
	GLchar* fragmentSource;
	fragmentSource = filetobuf("fragment.glsl");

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
		std::cerr << "ERROR: shader program 연결 실패\n" << errorLog << std::endl;
		return false;
	}
	glUseProgram(shaderID);
	return shaderID;
}

GLvoid drawScene()
{
	// 배경색 설정
	glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
	glClear(GL_COLOR_BUFFER_BIT);

	glUseProgram(shaderProgramID);

	// 모든 삼각형들 그리기
	for (const auto& tri : triangles) {
		GLint vColorLocation = glGetUniformLocation(shaderProgramID, "vColor");
		if (vColorLocation != -1) {
			glUniform3fv(vColorLocation, 1, tri.color);
		}

		glBindVertexArray(tri.VAO);

		if (drawFilled) {
			glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
		}
		else {
			glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
			glLineWidth(2.0f);
		}

		glDrawArrays(GL_TRIANGLES, 0, 3);
	}

	glBindVertexArray(0);
	glutSwapBuffers();
}

GLvoid Reshape(int w, int h)
{
	glViewport(0, 0, w, h);
	width = w;
	height = h;
}

GLvoid keyboard(unsigned char key, int x, int y)
{
	int requestedMovement = 0;

	switch (key) {
	case '1':
		requestedMovement = 1;
		break;
	case '2':
		requestedMovement = 2;
		break;
	case '3':
		requestedMovement = 3;
		break;
	case '4':
		requestedMovement = 4;
		break;
	default:
		return; // 다른 키는 무시
	}

	// 토글 로직
	if (currentMovementType == requestedMovement) {
		// 같은 키를 다시 눌렀을 때: 움직임 일시정지/재개
		bool anyMoving = false;
		for (const auto& tri : triangles) {
			if (tri.isMoving) {
				anyMoving = true;
				break;
			}
		}

		// 현재 움직이고 있으면 정지, 정지되어 있으면 재개
		for (auto& tri : triangles) {
			tri.isMoving = !anyMoving;
		}

		if (anyMoving) {
			std::cout << "움직임 일시정지" << std::endl;
		}
		else {
			std::cout << "움직임 재개" << std::endl;
		}
	}
	else {
		// 다른 키를 눌렀을 때: 새로운 움직임 타입으로 변경
		currentMovementType = requestedMovement;

		switch (requestedMovement) {
		case 1:
			// 튕기기 이동
			for (auto& tri : triangles) {
				setMovementType(tri, true, false, false, false);
				tri.isMoving = true;
			}
			std::cout << "1: 튕기기 이동 모드" << std::endl;
			break;
		case 2:
			// 좌우 지그재그 이동
			for (auto& tri : triangles) {
				setMovementType(tri, false, true, false, false);
				tri.isMoving = true;
				tri.zigzagDirection = (rand() % 2 == 0) ? 1 : -1;
			}
			std::cout << "2: 지그재그 이동 모드" << std::endl;
			break;
		case 3:
			// 사각 스파이럴 이동
			for (auto& tri : triangles) {
				setMovementType(tri, false, false, true, false);
				tri.isMoving = true;
				tri.spiralCenterX = tri.centerX;
				tri.spiralCenterY = tri.centerY;
				tri.spiralRadius = 0.1f;
				tri.angle = 0.0f;
			}
			std::cout << "3: 사각 스파이럴 이동 모드" << std::endl;
			break;
		case 4:
			// 원 스파이럴 이동
			for (auto& tri : triangles) {
				setMovementType(tri, false, false, false, true);
				tri.isMoving = true;
				tri.spiralCenterX = tri.centerX;
				tri.spiralCenterY = tri.centerY;
				tri.spiralRadius = 0.1f;
				tri.angle = 0.0f;
			}
			std::cout << "4: 원 스파이럴 이동 모드" << std::endl;
			break;
		}
	}
}

void Timer(int value)
{
	updateTriangles();
	glutPostRedisplay();
	glutTimerFunc(16, Timer, 0); // 60 FPS
}

void Mouse(int button, int state, int x, int y)
{
	if (state == GLUT_DOWN)
	{
		float ndcX = screenX(x);
		float ndcY = screenY(y);

		if (button == GLUT_LEFT_BUTTON) {
			// 모든 삼각형 삭제 후 새로 생성
			clearAllTriangles();
			createTriangle(ndcX, ndcY);
			std::cout << "새로운 삼각형이 생성되었습니다." << std::endl;
		}
		else if (button == GLUT_RIGHT_BUTTON) {
			// 오른쪽 마우스: 삼각형 추가 (최대 10개)
			if (triangles.size() < 10) {
				createTriangle(ndcX, ndcY);
				std::cout << "삼각형이 추가되었습니다. (총 " << triangles.size() << "개)" << std::endl;
			}
			else {
				std::cout << "최대 개수에 도달했습니다." << std::endl;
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

// 랜덤 색상 생성
void generateRandomColor(float color[3])
{
	color[0] = (float)rand() / RAND_MAX; // Red
	color[1] = (float)rand() / RAND_MAX; // Green  
	color[2] = (float)rand() / RAND_MAX; // Blue
}

// 삼각형 생성 (사분면 개념 제거)
void createTriangle(float x, float y)
{
	Triangle newTriangle;
	newTriangle.centerX = x;
	newTriangle.centerY = y;
	newTriangle.size = TRIANGLE_SIZE; // 일정한 크기 사용

	// 랜덤 색상 설정
	generateRandomColor(newTriangle.color);

	// 움직임 관련 초기화
	newTriangle.speed = 0.005f + ((float)rand() / RAND_MAX) * 0.010f; // 0.005 ~ 0.015
	newTriangle.velocityX = ((float)rand() / RAND_MAX - 0.5f) * newTriangle.speed * 2;
	newTriangle.velocityY = ((float)rand() / RAND_MAX - 0.5f) * newTriangle.speed * 2;

	// 모든 움직임 타입을 false로 초기화
	setMovementType(newTriangle, false, false, false, false);

	newTriangle.angle = 0.0f;
	newTriangle.spiralRadius = 0.1f;
	newTriangle.zigzagDirection = 1;
	newTriangle.spiralCenterX = x;
	newTriangle.spiralCenterY = y;
	newTriangle.isMoving = false;

	// 새로 추가한 변수들 초기화
	newTriangle.moved = 0; // 0: 오른쪽, 1: 위, 2: 왼쪽, 3: 아래
	// 각 삼각형의 개별 경계선 설정 (랜덤하게)
	float borderOffset = 0.1f + ((float)rand() / RAND_MAX) * 0.3f; // 0.1 ~ 0.4
	newTriangle.boradL = -1.0f + borderOffset;
	newTriangle.boradR = 1.0f - borderOffset;
	newTriangle.boradU = 1.0f - borderOffset;
	newTriangle.boradD = -1.0f + borderOffset;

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
	triangles.push_back(newTriangle);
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

// 초기 삼각형들 생성 (사분면 개념 없이)
void createInitialTriangles()
{
	// 화면 중앙에 하나의 삼각형 생성
	createTriangle(0.0f, 0.0f);
	
	// 추가로 몇 개의 랜덤 위치에 삼각형 생성
	for (int i = 0; i < 3; i++) {
		float randomX = ((float)rand() / RAND_MAX - 0.5f) * 1.5f; // -0.75 ~ 0.75
		float randomY = ((float)rand() / RAND_MAX - 0.5f) * 1.5f; // -0.75 ~ 0.75
		createTriangle(randomX, randomY);
	}

	std::cout << "초기 삼각형들이 생성되었습니다. (총 " << triangles.size() << "개)" << std::endl;
}

// 모든 삼각형 삭제
void clearAllTriangles()
{
	for (auto& tri : triangles) {
		glDeleteVertexArrays(1, &tri.VAO);
		glDeleteBuffers(1, &tri.VBO);
	}
	triangles.clear();
}

// 움직임 타입 설정 (bool 플래그로 관리)
void setMovementType(Triangle& tri, bool bounce, bool zigzag, bool squareSpiral, bool circleSpiral)
{
	tri.isBouncing = bounce;
	tri.isZigzag = zigzag;
	tri.isSquareSpiral = squareSpiral;
	tri.isCircleSpiral = circleSpiral;
}

// 모든 삼각형 업데이트
void updateTriangles()
{
	for (auto& tri : triangles) {
		if (!tri.isMoving) continue;

		if (tri.isBouncing) {
			updateBounceMovement(tri);
		}
		else if (tri.isZigzag) {
			updateZigzagMovement(tri);
		}
		else if (tri.isSquareSpiral) {
			updateSquareSpiralMovement(tri);
		}
		else if (tri.isCircleSpiral) {
			updateCircleSpiralMovement(tri);
		}
		
		updateTriangleVertices(tri);
	}
}

// 튕기기 움직임
void updateBounceMovement(Triangle& tri)
{
	tri.centerX += tri.velocityX;
	tri.centerY += tri.velocityY;

	// 경계 충돌 검사 및 방향 전환
	if (tri.centerX + tri.size/2 >= 1.0f || tri.centerX - tri.size/2 <= -1.0f) {
		tri.velocityX = -tri.velocityX;
	}
	if (tri.centerY + tri.size/2 >= 1.0f || tri.centerY - tri.size/2 <= -1.0f) {
		tri.velocityY = -tri.velocityY;
	}

	// 경계를 벗어나지 않도록 위치 조정
	tri.centerX = std::max(-1.0f + tri.size/2, std::min(1.0f - tri.size/2, tri.centerX));
	tri.centerY = std::max(-1.0f + tri.size/2, std::min(1.0f - tri.size/2, tri.centerY));
}

// 지그재그 움직임
void updateZigzagMovement(Triangle& tri)
{
	
	tri.centerX += tri.speed * tri.zigzagDirection;

	// 좌우 경계에서 방향 전환
	if (tri.centerX + tri.size / 2 >= 1.0f || tri.centerX - tri.size / 2 <= -1.0f) {
		tri.zigzagDirection = -tri.zigzagDirection; // 좌우 방향만 전환
		tri.centerY += tri.speed; // 한 칸 더 아래로 이동
	}

	// 상하 경계에서 방향 전환
	if (tri.centerY + tri.size / 2 >= 1.0f) {
		tri.speed = -abs(tri.speed); // 아래쪽으로
	}
	else if (tri.centerY - tri.size / 2 <= -1.0f) {
		tri.speed = abs(tri.speed);  // 위쪽으로
	}

	// 경계를 벗어나지 않도록 위치 조정
	tri.centerX = std::max(-1.0f + tri.size / 2, std::min(1.0f - tri.size / 2, tri.centerX));
	tri.centerY = std::max(-1.0f + tri.size / 2, std::min(1.0f - tri.size / 2, tri.centerY));
}

// 사각 스파이럴 움직임 - 개별 경계선과 방향 변수 활용
void updateSquareSpiralMovement(Triangle& tri)
{
	// 중앙에 도달했는지 확인
	float distanceToCenter = sqrt(tri.centerX * tri.centerX + tri.centerY * tri.centerY);
	if (distanceToCenter < 0.05f) {
		// 중앙에 도달하면 개별 경계선의 랜덤한 위치로 재배치
		int edge = rand() % 4;
		switch (edge) {
		case 0: // 상단 경계
			tri.centerX = tri.boradL + (tri.boradR - tri.boradL) * ((float)rand() / RAND_MAX);
			tri.centerY = tri.boradU;
			tri.moved = 3; // 아래쪽으로 시작
			break;
		case 1: // 우측 경계
			tri.centerX = tri.boradR;
			tri.centerY = tri.boradD + (tri.boradU - tri.boradD) * ((float)rand() / RAND_MAX);
			tri.moved = 2; // 왼쪽으로 시작
			break;
		case 2: // 하단 경계
			tri.centerX = tri.boradL + (tri.boradR - tri.boradL) * ((float)rand() / RAND_MAX);
			tri.centerY = tri.boradD;
			tri.moved = 1; // 위쪽으로 시작
			break;
		case 3: // 좌측 경계
			tri.centerX = tri.boradL;
			tri.centerY = tri.boradD + (tri.boradU - tri.boradD) * ((float)rand() / RAND_MAX);
			tri.moved = 0; // 오른쪽으로 시작
			break;
		}
		tri.spiralRadius = 0.05f; // 스파이럴 크기 초기화
		return;
	}

	// 현재 방향으로 이동
	float moveSpeed = tri.speed * 1.5f;
	switch (tri.moved) {
	case 0: // 오른쪽으로 이동
		tri.centerX += moveSpeed;
		// 개별 경계에 도달하면 방향 전환
		if (tri.centerX >= tri.boradR - tri.spiralRadius) {
			tri.moved = 1; // 위로 전환
			tri.spiralRadius += 0.02f; // 스파이럴 크기 증가
		}
		break;
	case 1: // 위로 이동
		tri.centerY += moveSpeed;
		if (tri.centerY >= tri.boradU - tri.spiralRadius) {
			tri.moved = 2; // 왼쪽으로 전환
			tri.spiralRadius += 0.02f;
		}
		break;
	case 2: // 왼쪽으로 이동
		tri.centerX -= moveSpeed;
		if (tri.centerX <= tri.boradL + tri.spiralRadius) {
			tri.moved = 3; // 아래로 전환
			tri.spiralRadius += 0.02f;
		}
		break;
	case 3: // 아래로 이동
		tri.centerY -= moveSpeed;
		if (tri.centerY <= tri.boradD + tri.spiralRadius) {
			tri.moved = 0; // 오른쪽으로 전환
			tri.spiralRadius += 0.02f;
		}
		break;
	}

	// 중앙을 향한 추가적인 끌림 효과
	float pullStrength = 0.001f;
	tri.centerX += (-tri.centerX) * pullStrength;
	tri.centerY += (-tri.centerY) * pullStrength;

	// 전역 경계를 벗어나지 않도록 보정
	tri.centerX = std::max(-0.95f, std::min(0.95f, tri.centerX));
	tri.centerY = std::max(-0.95f, std::min(0.95f, tri.centerY));
}
// 원 스파이럴 움직임
void updateCircleSpiralMovement(Triangle& tri)
{
	tri.angle += 0.05f;
	tri.spiralRadius += 0.001f;

	tri.centerX = tri.spiralCenterX + tri.spiralRadius * cos(tri.angle);
	tri.centerY = tri.spiralCenterY + tri.spiralRadius * sin(tri.angle);

	// 경계 검사
	if (tri.centerX + tri.size/2 >= 1.0f || tri.centerX - tri.size/2 <= -1.0f ||
		tri.centerY + tri.size/2 >= 1.0f || tri.centerY - tri.size/2 <= -1.0f) {
		tri.spiralRadius = 0.1f;
		tri.angle = 0.0f;
		tri.spiralCenterX = tri.centerX;
		tri.spiralCenterY = tri.centerY;
	}
}

// 삼각형 정점 업데이트
void updateTriangleVertices(Triangle& tri)
{
	float halfBase = tri.size * 0.5f;
	float height = tri.size;

	tri.vertices[0] = tri.centerX;                    // 위쪽 꼭짓점 X
	tri.vertices[1] = tri.centerY + height * 0.9f;   // 위쪽 꼭짓점 Y
	tri.vertices[3] = tri.centerX - halfBase;         // 왼쪽 아래 X
	tri.vertices[4] = tri.centerY - height * 0.3f;   // 왼쪽 아래 Y
	tri.vertices[6] = tri.centerX + halfBase;         // 오른쪽 아래 X
	tri.vertices[7] = tri.centerY - height * 0.3f;   // 오른쪽 아래 Y

	// VBO 업데이트
	glBindBuffer(GL_ARRAY_BUFFER, tri.VBO);
	glBufferSubData(GL_ARRAY_BUFFER, 0, tri.vertices.size() * sizeof(float), tri.vertices.data());
}