#include <iostream>
#include <gl/glew.h>
#include <gl/freeglut.h>
#include <gl/freeglut_ext.h>
#include <random>
#include <vector>
#include <cmath>

// 구조체 정의
struct Block {
    float x, y;          // 위치
    float width, height; // 크기
    float r, g, b;       // 색상
    bool isPlaced;       // 보드에 올바르게 배치되었는지
    bool isDragging;     // 드래그 중인지
};

struct BoardCell {
    float x, y;          // 위치
    float width, height; // 크기
    float r, g, b;       // 색상
    bool isFilled;       // 블록으로 채워졌는지
};

// 전역 변수
std::vector<Block> blocks;
std::vector<BoardCell> boardCells;
bool isDragging = false;
int draggedBlockIndex = -1;
int mouseX, mouseY;
float dragOffsetX, dragOffsetY;

// 함수 선언
GLvoid drawScene(GLvoid);
GLvoid Reshape(int w, int h);
GLvoid mouse(int button, int state, int x, int y);
GLvoid motion(int x, int y);
GLvoid keyboard(unsigned char key, int x, int y);
void initializeGame();
void drawRectangle(float x, float y, float width, float height, float r, float g, float b);
void checkBlockPlacement(int blockIndex);
bool isPointInRect(float px, float py, float rx, float ry, float rw, float rh);
float randomFloat(float min, float max);
void generateRandomColor(float& r, float& g, float& b);

void main(int argc, char** argv) {

    // -- 윈도우 생성하기
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA);
    glutInitWindowPosition(0, 0);
    glutInitWindowSize(800, 600);
    glutCreateWindow("Block Matching Game");

    // -- GLEW 초기화하기
    glewExperimental = GL_TRUE;
    if (glewInit() != GLEW_OK) {
        std::cerr << "Unable to initialize GLEW" << std::endl;
        exit(EXIT_FAILURE);
    }
    else
        std::cout << "GLEW Initialized\n";

    // 게임 초기화
    initializeGame();

    // 콜백 함수 등록
    glutDisplayFunc(drawScene);
    glutReshapeFunc(Reshape);
    glutMouseFunc(mouse);
    glutMotionFunc(motion);
    glutKeyboardFunc(keyboard);

    std::cout << "=== 블록 맞추기 게임 ===\n";
    std::cout << "마우스로 우측 블록을 드래그하여 좌측 보드에 맞춰주세요\n";
    std::cout << "r: 리셋, q: 종료\n\n";

    glutMainLoop();
}

void initializeGame() {
    blocks.clear();
    boardCells.clear();

    // 랜덤 시드 설정
    srand(time(nullptr));

    // 보드 셀 위치와 크기 정보
    std::vector<std::vector<float>> cellPositions = {
        {-0.8f, 0.3f, 0.2f, 0.15f},   // x, y, width, height
        {-0.6f, 0.3f, 0.15f, 0.15f},
        {-0.45f, 0.3f, 0.25f, 0.15f},
        {-0.8f, 0.1f, 0.3f, 0.2f},
        {-0.5f, 0.1f, 0.2f, 0.2f},
        {-0.8f, -0.15f, 0.15f, 0.25f},
        {-0.65f, -0.15f, 0.35f, 0.25f},
        {-0.8f, -0.45f, 0.25f, 0.15f},
        {-0.55f, -0.45f, 0.2f, 0.15f},
        {-0.35f, -0.45f, 0.15f, 0.15f},
        {-0.8f, -0.65f, 0.4f, 0.2f},
        {-0.4f, -0.65f, 0.2f, 0.2f}
    };

    // 좌측 보드판 생성 (랜덤 색상으로)
    for (const auto& pos : cellPositions) {
        BoardCell cell;
        cell.x = pos[0];
        cell.y = pos[1];
        cell.width = pos[2];
        cell.height = pos[3];
        
        // 랜덤 색상 생성
        generateRandomColor(cell.r, cell.g, cell.b);
        
        cell.isFilled = false;
        boardCells.push_back(cell);
    }

    // 우측에 배치할 블록들 생성 (보드 셀과 동일한 크기와 색상)
    for (int i = 0; i < boardCells.size(); ++i) {
        Block block;
        block.width = boardCells[i].width;
        block.height = boardCells[i].height;
        block.r = boardCells[i].r;
        block.g = boardCells[i].g;
        block.b = boardCells[i].b;
        
        // 우측 영역에 랜덤 배치
        block.x = randomFloat(0.2f, 0.7f);
        block.y = randomFloat(-0.7f, 0.7f);
        block.isPlaced = false;
        block.isDragging = false;

        blocks.push_back(block);
    }
}

void generateRandomColor(float& r, float& g, float& b) {
    // 너무 어둡지 않고 구별하기 쉬운 색상 생성
    r = randomFloat(0.3f, 1.0f);
    g = randomFloat(0.3f, 1.0f);
    b = randomFloat(0.3f, 1.0f);
    
    // 색상이 너무 밝거나 회색에 가깝지 않도록 조정
    float maxVal = std::max({r, g, b});
    if (maxVal < 0.6f) {
        // 너무 어두우면 가장 큰 값을 밝게 조정
        if (r == maxVal) r = randomFloat(0.7f, 1.0f);
        else if (g == maxVal) g = randomFloat(0.7f, 1.0f);
        else b = randomFloat(0.7f, 1.0f);
    }
}

GLvoid drawScene() {
    glClearColor(0.9f, 0.9f, 0.9f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    // 보드판 그리기 (좌측)
    for (const auto& cell : boardCells) {
        if (!cell.isFilled) {
            // 빈 셀은 연한 회색 테두리로 표시
            drawRectangle(cell.x, cell.y, cell.width, cell.height, 0.7f, 0.7f, 0.7f);
        }
    }

    // 블록들 그리기 (우측 + 배치된 블록)
    for (const auto& block : blocks) {
        drawRectangle(block.x, block.y, block.width, block.height, block.r, block.g, block.b);
    }

    glutSwapBuffers();
}

void drawRectangle(float x, float y, float width, float height, float r, float g, float b) {
    glColor3f(r, g, b);
    glBegin(GL_QUADS);
    glVertex2f(x, y);
    glVertex2f(x + width, y);
    glVertex2f(x + width, y + height);
    glVertex2f(x, y + height);
    glEnd();

    // 테두리 그리기
    glColor3f(0.0f, 0.0f, 0.0f);
    glLineWidth(2.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(x, y);
    glVertex2f(x + width, y);
    glVertex2f(x + width, y + height);
    glVertex2f(x, y + height);
    glEnd();
}

GLvoid mouse(int button, int state, int x, int y) {
    // 화면 좌표를 OpenGL 좌표로 변환
    float glX = (x / 400.0f) - 1.0f;
    float glY = 1.0f - (y / 300.0f);

    if (button == GLUT_LEFT_BUTTON) {
        if (state == GLUT_DOWN) {
            // 블록 선택 확인 (아직 배치되지 않은 블록만)
            for (int i = 0; i < blocks.size(); ++i) {
                if (!blocks[i].isPlaced && 
                    isPointInRect(glX, glY, blocks[i].x, blocks[i].y, blocks[i].width, blocks[i].height)) {
                    isDragging = true;
                    draggedBlockIndex = i;
                    blocks[i].isDragging = true;
                    dragOffsetX = glX - blocks[i].x;
                    dragOffsetY = glY - blocks[i].y;
                    break;
                }
            }
        }
        else if (state == GLUT_UP) {
            if (isDragging && draggedBlockIndex != -1) {
                // 블록 배치 확인
                checkBlockPlacement(draggedBlockIndex);
                blocks[draggedBlockIndex].isDragging = false;
                isDragging = false;
                draggedBlockIndex = -1;
            }
        }
    }
}

GLvoid motion(int x, int y) {
    if (isDragging && draggedBlockIndex != -1) {
        // 화면 좌표를 OpenGL 좌표로 변환
        float glX = (x / 400.0f) - 1.0f;
        float glY = 1.0f - (y / 300.0f);

        blocks[draggedBlockIndex].x = glX - dragOffsetX;
        blocks[draggedBlockIndex].y = glY - dragOffsetY;
        
        glutPostRedisplay();
    }
}

void checkBlockPlacement(int blockIndex) {
    const float tolerance = 0.05f; // 허용 오차

    for (int i = 0; i < boardCells.size(); ++i) {
        if (boardCells[i].isFilled) continue;

        // 크기가 일치하는지 확인
        if (abs(blocks[blockIndex].width - boardCells[i].width) < 0.01f &&
            abs(blocks[blockIndex].height - boardCells[i].height) < 0.01f &&
            abs(blocks[blockIndex].r - boardCells[i].r) < 0.01f &&
            abs(blocks[blockIndex].g - boardCells[i].g) < 0.01f &&
            abs(blocks[blockIndex].b - boardCells[i].b) < 0.01f) {
            
            // 위치가 허용 범위 내에 있는지 확인
            if (abs(blocks[blockIndex].x - boardCells[i].x) < tolerance &&
                abs(blocks[blockIndex].y - boardCells[i].y) < tolerance) {
                
                // 블록을 정확한 위치에 배치
                blocks[blockIndex].x = boardCells[i].x;
                blocks[blockIndex].y = boardCells[i].y;
                blocks[blockIndex].isPlaced = true;
                boardCells[i].isFilled = true;

                std::cout << "블록이 올바르게 배치되었습니다! (" << (i + 1) << "번째 위치)\n";
                
                // 모든 블록이 배치되었는지 확인
                bool allPlaced = true;
                for (const auto& block : blocks) {
                    if (!block.isPlaced) {
                        allPlaced = false;
                        break;
                    }
                }
                
                if (allPlaced) {
                    std::cout << "축하합니다! 모든 블록을 올바르게 배치했습니다!\n";
                }
                
                return;
            }
        }
    }
}

GLvoid keyboard(unsigned char key, int x, int y) {
    switch (key) {
    case 'r':
    case 'R':
        std::cout << "게임을 리셋합니다.\n";
        initializeGame();
        glutPostRedisplay();
        break;
    case 'q':
    case 'Q':
        std::cout << "게임을 종료합니다.\n";
        exit(0);
        break;
    }
}

bool isPointInRect(float px, float py, float rx, float ry, float rw, float rh) {
    return (px >= rx && px <= rx + rw && py >= ry && py <= ry + rh);
}

float randomFloat(float min, float max) {
    return min + static_cast<float>(rand()) / (static_cast<float>(RAND_MAX / (max - min)));
}

GLvoid Reshape(int w, int h) {
    glViewport(0, 0, w, h);
}
