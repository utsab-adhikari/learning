#include <GL/glut.h>
#include <math.h>

 #ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

// Function to draw the polygon
void display(void) {
    // Clear the screen color buffer
    glClear(GL_COLOR_BUFFER_BIT);

    // Set polygon color (RGB: Orange/Coral)
    glColor3f(1.0f, 0.5f, 0.2f);

    // Number of sides for the regular polygon (6 = Hexagon)
    int numSides = 6;
    float radius = 0.5f;
    float centerX = 0.0f, centerY = 0.0f;

    // Begin drawing filled polygon
    glBegin(GL_POLYGON);
        for (int i = 0; i < numSides; i++) {
            // Calculate angle for each vertex in radians
            float angle = 2.0f * M_PI * i / numSides;
            
            // Calculate x and y coordinates
            float x = centerX + radius * cosf(angle);
            float y = centerY + radius * sinf(angle);
            
            glVertex2f(x, y);
        }
    glEnd();

    // Flush the rendering pipeline
    glFlush();
}

// Function to initialize OpenGL rendering properties
void init(void) {
    // Set background clear color (RGB: Dark Gray)
    glClearColor(0.15f, 0.15f, 0.15f, 1.0f);

    // Set coordinate system (2D Orthographic Projection)
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(-1.0, 1.0, -1.0, 1.0); // (left, right, bottom, top)
}

int main(int argc, char** argv) {
    // Initialize GLUT
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    
    // Set window dimensions and position
    glutInitWindowSize(500, 500);
    glutInitWindowPosition(100, 100);
    
    // Create the window
    glutCreateWindow("OpenGL Polygon in C");
    
    // Initialize graphics properties
    init();
    
    // Set display callback function
    glutDisplayFunc(display);
    
    // Enter the GLUT event processing loop
    glutMainLoop();
    
    return 0;
}
