#include <GL/freeglut.h> 
#include <math.h>
#include <stdio.h>

#define GRID_SIZE 80         // Increased detail for smoother lava
#define MOUNTAIN_WIDTH 0.2f 
#define MOUNTAIN_HEIGHT 6.0f
#define CRATER_WIDTH 1.5f   
#define LAVA_LEVEL 2.4f     

// Animation Variables
float flowTime = 0.0f;
float rotateY = 0.0f;

// Get Base Terrain Height
float get_volcano_height(float x, float z) {
    float r2 = x * x + z * z;
    float mountain = MOUNTAIN_HEIGHT * exp(-MOUNTAIN_WIDTH * r2);
    float crater = (MOUNTAIN_HEIGHT * 0.8f) * exp(-CRATER_WIDTH * r2);
    return mountain - crater;
}

// Initialization
void init() {
	// CHANGE BACKGROUND COLOR
    glClearColor(0.1f, 0.1f, 0.2f, 1.0f);

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_COLOR_MATERIAL);
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_NORMALIZE);

    GLfloat light_pos[] = { 0.0f, 20.0f, 10.0f, 1.0f };
    GLfloat white_light[] = { 1.0f, 1.0f, 1.0f, 1.0f };
    glLightfv(GL_LIGHT0, GL_POSITION, light_pos);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, white_light);
    glLightfv(GL_LIGHT0, GL_SPECULAR, white_light);
}

void reshape(int w, int h) {
    if (h == 0) h = 1;
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0f, (float)w / (float)h, 1.0f, 100.0f);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

// Determines if a point is Lava or Rock
bool is_lava(float x, float z, float r, float y) {
    // 1. Center Crater is always lava
    if (r < 1.2f && y > 3.0f) return true;

    // 2. Lava flowing down
    // atan2 to get angle around the volcano
    float angle = atan2(z, x);

    // Create 5 wavy rivers. 
    // "sin(5 * angle)" creates 5 paths. 
    // "+ sin(r * 2.0)" curves them as they go down
    float riverPath = sin(5.0f * angle + sin(r * 2.0f));

    // If riverPath > 0.8, we are inside a river.
    // Also stop lava before it hits the grass (y > 0.5)
    if (riverPath > 0.8f && y > 0.5f) return true;

    return false;
}

// Draw
void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();

	// CHANGE CAMERA POSITION OR ROTATION
    float camX = 22.0f * sin(rotateY);
    float camZ = 22.0f * cos(rotateY);
    gluLookAt(camX, 10.0, camZ, 0.0, 2.0, 0.0, 0.0, 1.0, 0.0);

    // Draw Mesh
    float range = 8.0f;
    float step = (range * 2.0f) / GRID_SIZE;

    glBegin(GL_QUADS);
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {

            float x1 = -range + i * step;
            float z1 = -range + j * step;
            float x2 = x1 + step;
            float z2 = z1 + step;

            // We calculate the properties for the center of the tile
            float midX = (x1 + x2) / 2.0f;
            float midZ = (z1 + z2) / 2.0f;
            float r = sqrt(midX * midX + midZ * midZ);
            float y = get_volcano_height(midX, midZ);

			// Color Logic
            if (is_lava(midX, midZ, r, y)) {
                // Lava logic
                // Make the color ripple DOWNWARDS (r - flowTime)
                float flow = sin(r * 3.0f - flowTime * 4.0f);

                // Pulse between Yellow and Red
                glColor3f(1.0f, 0.4f + 0.4f * flow, 0.0f);
            }
            else if (y > 2.0f) {
                glColor3f(0.2f, 0.2f, 0.2f); // CHANGE COLOR OF TOP ROCKS OR REMOVE
            }
            else if (y > 0.5f) {
				glColor3f(0.4f, 0.25f, 0.1f); // CHANGE COLOR OF LOWER ROCKS OR REMOVE
            }
            else {
                glColor3f(0.0f, 0.35f, 0.0f); // CHANGE GRASS COLOR AT BASE
            }

            // Draw the 4 corners of the tile
			// bump up lava on summit edges
            float h_boost = is_lava(midX, midZ, r, y) ? 0.1f * sin(r * 5.0f - flowTime * 5.0f) : 0.0f;

            // Simple Normal (Up/Out)
            glNormal3f(midX, y, midZ);

            glVertex3f(x1, get_volcano_height(x1, z1) + h_boost, z1);
            glVertex3f(x2, get_volcano_height(x2, z1) + h_boost, z1);
            glVertex3f(x2, get_volcano_height(x2, z2) + h_boost, z2);
            glVertex3f(x1, get_volcano_height(x1, z2) + h_boost, z2);
        }
    }
    glEnd();

    glutSwapBuffers();
}

void timer(int value) {
    flowTime += 0.05f;       // CHANGE LAVA FLOW SPEED
    rotateY += 0.005f;       // CHANGE CAMERA ROTATION SPEED
    glutPostRedisplay();
    glutTimerFunc(16, timer, 0);
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(800, 600);
    glutCreateWindow("Volcano with Rivers");

    init();

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutTimerFunc(0, timer, 0);

    glutMainLoop();
    return 0;
}