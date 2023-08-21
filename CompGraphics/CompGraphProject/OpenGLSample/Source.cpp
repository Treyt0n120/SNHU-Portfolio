#include <iostream>         // cout, cerr
#include <cstdlib>          // EXIT_FAILURE
#include <GL/glew.h>        // GLEW library
#include <GLFW/glfw3.h>     // GLFW library
#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>      // Image loading Utility functions

//system check
#ifdef _WIN32
#include <Windows.h>
#else
#include <unistd.h>
#endif

// GLM Math Header inclusions
#include <glm/glm.hpp>
#include <glm/gtx/transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <camera.h>

using namespace std; // Standard namespace

/*Shader program Macro*/
#ifndef GLSL
#define GLSL(Version, Source) "#version " #Version " core \n" #Source
#endif

// Unnamed namespace
namespace
{
    const char* const WINDOW_TITLE = "Treyton Tafolla Project "; // Macro for window title

    // Variables for window width and height
    const int WINDOW_WIDTH = 800;
    const int WINDOW_HEIGHT = 600;

    // Stores the GL data relative to a given mesh
    struct GLMesh
    {
        GLuint vao[5];         // Handle for the vertex array object
        GLuint vbos[9];     // Handles for the vertex buffer objects
        GLuint nIndices[5];    // Number of indices of the mesh
    };

    // Main GLFW window
    GLFWwindow* gWindow = nullptr;
    // Triangle mesh data
    GLMesh gMesh;
    // Texture id
    GLuint gTextureId[4];
    int texCount = 0;
    glm::vec2 gUVScale(5.0f, 5.0f);
    GLint gTexWrapMode = GL_CLAMP_TO_EDGE;
    // Shader program
    GLuint gProgramId;
    GLuint gLampProgramId;

    // camera
    Camera gCamera(glm::vec3(0.5f, 0.6f, 2.5f));
    float gLastX = WINDOW_WIDTH / 2.0f;
    float gLastY = WINDOW_HEIGHT / 2.0f;
    bool gFirstMouse = true;

    // timing
    float gDeltaTime = 0.0f; // time between current frame and last frame
    float gLastFrame = 0.0f;

    // Subject position and scale
    glm::vec3 gPyramidPosition(0.0f, 0.0f, 0.0f);
    glm::vec3 gPyramidScale(2.0f);

    //light color
    glm::vec3 gObjectColor(1.0f, 1.0f, 1.0f);
    glm::vec3 gLightColor(0.9f, 0.8f, 0.8f);
    glm::vec3 g2LightColor(1.0f, 1.0f, 1.0f);

    // Light position and scale
    glm::vec3 gLightPosition(3.0f, 3.0f, -3.0f);
    glm::vec3 gLightScale(0.2f);
    //glm::vec3 g2LightPosition(-1.5f, 0.0f, 0.0f);
    //glm::vec3 g2LightScale(0.1f);

    //next lines are for toggling the projection
    bool isProjection = true;
    // Creates a perspective projection
    glm::mat4 projection = glm::perspective(glm::radians(gCamera.Zoom), (GLfloat)WINDOW_WIDTH / (GLfloat)WINDOW_HEIGHT, 0.1f, 100.0f);

}

/* User-defined Function prototypes to:
 * initialize the program, set the window size,
 * redraw graphics on the window when resized,
 * and render graphics on the screen
 */
bool UInitialize(int, char* [], GLFWwindow** window);
void UResizeWindow(GLFWwindow* window, int width, int height);
void UProcessInput(GLFWwindow* window);
void UMousePositionCallback(GLFWwindow* window, double xpos, double ypos);
void UMouseScrollCallback(GLFWwindow* window, double xoffset, double yoffset);
void UMouseButtonCallback(GLFWwindow* window, int button, int action, int mods);
void UCreateMesh(GLMesh& mesh);
void UDestroyMesh(GLMesh& mesh);
bool UCreateTexture(const char* filename, GLuint& textureId);
void UDestroyTexture(GLuint textureId);
void URender();
bool UCreateShaderProgram(const char* vtxShaderSource, const char* fragShaderSource, GLuint& programId);
void UDestroyShaderProgram(GLuint programId);


/* Vertex Shader Source Code*/
const GLchar* vertexShaderSource = GLSL(440,
    layout(location = 0) in vec3 position;// VAP position 0 for vertex position data
layout(location = 1) in vec3 normal; // VAP position 1 for normals
layout(location = 2) in vec2 textureCoordinate;// VAP position 3 for texture data

out vec2 vertexTextureCoordinate;
out vec3 vertexNormal; // For outgoing normals to fragment shader
out vec3 vertexFragmentPos; // For outgoing color / pixels to fragment shader



//Global variables for the transform matrices
uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

void main()
{
    gl_Position = projection * view * model * vec4(position, 1.0f); // transforms vertices to clip coordinates
    vertexTextureCoordinate = textureCoordinate;
}
);

/* pyramid Vertex Shader Source Code*/
const GLchar* pyramidVertexShaderSource = GLSL(440,

    layout(location = 0) in vec3 position; // VAP position 0 for vertex position data
layout(location = 1) in vec3 normal; // VAP position 1 for normals
layout(location = 2) in vec2 textureCoordinate;

out vec3 vertexNormal; // For outgoing normals to fragment shader
out vec3 vertexFragmentPos; // For outgoing color / pixels to fragment shader
out vec2 vertexTextureCoordinate;

//Uniform / Global variables for the  transform matrices
uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

void main()
{
    gl_Position = projection * view * model * vec4(position, 1.0f); // Transforms vertices into clip coordinates

    vertexFragmentPos = vec3(model * vec4(position, 1.0f)); // Gets fragment / pixel position in world space only (exclude view and projection)

    vertexNormal = mat3(transpose(inverse(model))) * normal; // get normal vectors in world space only and exclude normal translation properties
    vertexTextureCoordinate = textureCoordinate;
}
);


/* pyramid Fragment Shader Source Code*/
const GLchar* pyramidFragmentShaderSource = GLSL(440,

    in vec3 vertexNormal; // For incoming normals
in vec3 vertexFragmentPos; // For incoming fragment position
in vec2 vertexTextureCoordinate;

out vec4 fragmentColor; // For outgoing pyramid color to the GPU

// Uniform / Global variables for object color, light color, light position, and camera/view position
uniform vec3 objectColor;
uniform vec3 lightColor;
uniform vec3 lightPos;
uniform vec3 viewPosition;
uniform sampler2D uTexture; // Useful when working with multiple textures
uniform vec2 uvScale;

void main()
{
    /*Phong lighting model calculations to generate ambient, diffuse, and specular components*/

    //Calculate Ambient lighting*/
    float ambientStrength = 0.2f; // Set ambient or global lighting strength
    vec3 ambient = ambientStrength * lightColor; // Generate ambient light color

    //Calculate Diffuse lighting*/
    vec3 norm = normalize(vertexNormal); // Normalize vectors to 1 unit
    vec3 lightDirection = normalize(lightPos - vertexFragmentPos); // Calculate distance (light direction) between light source and fragments/pixels on pyramid
    float impact = max(dot(norm, lightDirection), 0.0);// Calculate diffuse impact by generating dot product of normal and light
    vec3 diffuse = impact * lightColor; // Generate diffuse light color

    //Calculate Specular lighting*/
    float specularIntensity = 1.0f; // Set specular light strength
    if (lightColor == glm::vec3(0.0f, 0.0f, 1.0f)) {
        specularIntensity = 0.1f;
    }
    float highlightSize = 16.0f; // Set specular highlight size
    vec3 viewDir = normalize(viewPosition - vertexFragmentPos); // Calculate view direction
    vec3 reflectDir = reflect(-lightDirection, norm);// Calculate reflection vector
    //Calculate specular component
    float specularComponent = pow(max(dot(viewDir, reflectDir), 0.0), highlightSize);
    vec3 specular = specularIntensity * specularComponent * lightColor;

    // Texture holds the color to be used for all three components
    vec4 textureColor = texture(uTexture, vertexTextureCoordinate * uvScale);

    // Calculate phong result
    vec3 phong = (ambient + diffuse + specular) * textureColor.xyz;

    fragmentColor = vec4(phong, 1.0); // Send lighting results to GPU
}
);


/* Lamp Shader Source Code*/
const GLchar* lampVertexShaderSource = GLSL(440,

    layout(location = 0) in vec3 position; // VAP position 0 for vertex position data

        //Uniform / Global variables for the  transform matrices
uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

void main()
{
    gl_Position = projection * view * model * vec4(position, 1.0f); // Transforms vertices into clip coordinates
}
);

/* Fragment Shader Source Code*/
const GLchar* lampFragmentShaderSource = GLSL(440,

    out vec4 fragmentColor; // For outgoing lamp color (smaller cube) to the GPU

void main()
{
    fragmentColor = vec4(1.0f); // Set color to white (1.0f,1.0f,1.0f) with alpha 1.0
}
);

/* Fragment Shader Source Code*/
const GLchar* fragmentShaderSource = GLSL(440,
    in vec2 vertexTextureCoordinate;

out vec4 fragmentColor;

uniform sampler2D uTexture;

void main()
{
    fragmentColor = texture(uTexture, vertexTextureCoordinate); // Sends texture to the GPU for rendering
}
);

// Images are loaded with Y axis going down, but OpenGL's Y axis goes up, so let's flip it
void flipImageVertically(unsigned char* image, int width, int height, int channels)
{
    for (int j = 0; j < height / 2; ++j)
    {
        int index1 = j * width * channels;
        int index2 = (height - 1 - j) * width * channels;

        for (int i = width * channels; i > 0; --i)
        {
            unsigned char tmp = image[index1];
            image[index1] = image[index2];
            image[index2] = tmp;
            ++index1;
            ++index2;
        }
    }
}



int main(int argc, char* argv[])
{
    if (!UInitialize(argc, argv, &gWindow))
        return EXIT_FAILURE;

    // Create the mesh
    UCreateMesh(gMesh); // Calls the function to create the Vertex Buffer Object

    // Create the shader programs
    if (!UCreateShaderProgram(pyramidVertexShaderSource, pyramidFragmentShaderSource, gProgramId))
        return EXIT_FAILURE;

    if (!UCreateShaderProgram(lampVertexShaderSource, lampFragmentShaderSource, gLampProgramId))
        return EXIT_FAILURE;

    // Load texture
    //black.jpg attribution https://www.freepik.com/free-photo/black-silk-fabric-texture-background_8760759.htm#query=black%20silk%20background&position=0&from_view=keyword&track=ais Image by Racool_studio on Freepik
    //others are no-attribution open source
    const char* fileNames[] = { "switchTex.jpg", "grey.png", "blue.png", "black.jpg"};

    if (!UCreateTexture(fileNames[0], gTextureId[0]))
    {
        cout << "Failed to load texture " << fileNames[0] << endl;
        return EXIT_FAILURE;
    }
    if (!UCreateTexture(fileNames[1], gTextureId[1]))
    {
        cout << "Failed to load texture " << fileNames[1] << endl;
        return EXIT_FAILURE;
    }
    if (!UCreateTexture(fileNames[2], gTextureId[2]))
    {
        cout << "Failed to load texture " << fileNames[2] << endl;
        return EXIT_FAILURE;
    }    
    if (!UCreateTexture(fileNames[3], gTextureId[3]))
    {
        cout << "Failed to load texture " << fileNames[3] << endl;
        return EXIT_FAILURE;
    }

    // tell opengl for each sampler to which texture unit it belongs to (only has to be done once)
    glUseProgram(gProgramId);

    // Sets the background color of the window to grey (it will be implicitely used by glClear)
    glClearColor(0.4f, 0.4f, 0.4f, 1.0f);

    // render loop
    // -----------
    while (!glfwWindowShouldClose(gWindow))
    {
        // per-frame timing
        // --------------------
        float currentFrame = glfwGetTime();
        gDeltaTime = currentFrame - gLastFrame;
        gLastFrame = currentFrame;

        // input
        // -----
        UProcessInput(gWindow);

        // Render this frame
        URender();

        glfwPollEvents();
    }

    // Release mesh data
    UDestroyMesh(gMesh);

    // Release texture
    UDestroyTexture(gTextureId[0]);
    UDestroyTexture(gTextureId[1]);
    UDestroyTexture(gTextureId[2]);
    UDestroyTexture(gTextureId[3]);

    // Release shader program
    UDestroyShaderProgram(gProgramId);

    exit(EXIT_SUCCESS); // Terminates the program successfully
}


// Initialize GLFW, GLEW, and create a window
bool UInitialize(int argc, char* argv[], GLFWwindow** window)
{
    // GLFW: initialize and configure
    // ------------------------------
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 4);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

    // GLFW: window creation
    // ---------------------
    * window = glfwCreateWindow(WINDOW_WIDTH, WINDOW_HEIGHT, WINDOW_TITLE, NULL, NULL);
    if (*window == NULL)
    {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return false;
    }
    glfwMakeContextCurrent(*window);
    glfwSetFramebufferSizeCallback(*window, UResizeWindow);
    glfwSetCursorPosCallback(*window, UMousePositionCallback);
    glfwSetScrollCallback(*window, UMouseScrollCallback);
    glfwSetMouseButtonCallback(*window, UMouseButtonCallback);

    // tell GLFW to capture our mouse
    glfwSetInputMode(*window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    // GLEW: initialize
    // ----------------
    // Note: if using GLEW version 1.13 or earlier
    glewExperimental = GL_TRUE;
    GLenum GlewInitResult = glewInit();

    if (GLEW_OK != GlewInitResult)
    {
        std::cerr << glewGetErrorString(GlewInitResult) << std::endl;
        return false;
    }

    // Displays GPU OpenGL version
    cout << "INFO: OpenGL Version: " << glGetString(GL_VERSION) << endl;

    return true;
}


// process all input: query GLFW whether relevant keys are pressed/released this frame and react accordingly
void UProcessInput(GLFWwindow* window)
{
    static const float cameraSpeed = 2.5f;

    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);

    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
        gCamera.ProcessKeyboard(FORWARD, gDeltaTime);
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
        gCamera.ProcessKeyboard(BACKWARD, gDeltaTime);
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
        gCamera.ProcessKeyboard(LEFT, gDeltaTime);
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
        gCamera.ProcessKeyboard(RIGHT, gDeltaTime);
    if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS)
        gCamera.ProcessKeyboard(UP, gDeltaTime);
    if (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS)
        gCamera.ProcessKeyboard(DOWN, gDeltaTime);
    if (glfwGetKey(window, GLFW_KEY_P) == GLFW_PRESS) {
        if (isProjection == true)
            projection = glm::ortho(-5.0f, 5.0f, -5.0f, 5.0f, 0.1f, 100.0f);
        if (isProjection == false)
            projection = glm::perspective(glm::radians(gCamera.Zoom), (GLfloat)WINDOW_WIDTH / (GLfloat)WINDOW_HEIGHT, 0.1f, 100.0f);
        isProjection = !isProjection;
        Sleep(100); //sleep prevents unwanted rapid toggling
    }
}


// glfw: whenever the window size changed (by OS or user resize) this callback function executes
void UResizeWindow(GLFWwindow* window, int width, int height)
{
    glViewport(0, 0, width, height);
}


// glfw: whenever the mouse moves, this callback is called
// -------------------------------------------------------
void UMousePositionCallback(GLFWwindow* window, double xpos, double ypos)
{
    if (gFirstMouse)
    {
        gLastX = xpos;
        gLastY = ypos;
        gFirstMouse = false;
    }

    float xoffset = xpos - gLastX;
    float yoffset = gLastY - ypos; // reversed since y-coordinates go from bottom to top

    gLastX = xpos;
    gLastY = ypos;

    gCamera.ProcessMouseMovement(xoffset, yoffset);
}


// glfw: whenever the mouse scroll wheel scrolls, this callback is called
// ----------------------------------------------------------------------
void UMouseScrollCallback(GLFWwindow* window, double xoffset, double yoffset)
{
    gCamera.ProcessMouseScroll(yoffset);
}

// glfw: handle mouse button events
// --------------------------------
void UMouseButtonCallback(GLFWwindow* window, int button, int action, int mods)
{
    switch (button)
    {
    case GLFW_MOUSE_BUTTON_LEFT:
    {
        if (action == GLFW_PRESS)
            cout << "Left mouse button pressed" << endl;
        else
            cout << "Left mouse button released" << endl;
    }
    break;

    case GLFW_MOUSE_BUTTON_MIDDLE:
    {
        if (action == GLFW_PRESS)
            cout << "Middle mouse button pressed" << endl;
        else
            cout << "Middle mouse button released" << endl;
    }
    break;

    case GLFW_MOUSE_BUTTON_RIGHT:
    {
        if (action == GLFW_PRESS)
            cout << "Right mouse button pressed" << endl;
        else
            cout << "Right mouse button released" << endl;
    }
    break;

    default:
        cout << "Unhandled mouse button event" << endl;
        break;
    }
}

// Functioned called to render a frame
void URender()
{
    // Enable z-depth
    glEnable(GL_DEPTH_TEST);

    // Clear the frame and z buffers
    glClearColor(0.2f, 0.2f, 0.2f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    // Activate the pyramid VAO (used by pyramid and lamp)
    glBindVertexArray(gMesh.vao[1]);

    // pyramid: draw pyramid
    //----------------
    // Set the shader to be used
    glUseProgram(gProgramId);

    // Model matrix: transformations are applied right-to-left order
    glm::mat4 model = glm::translate(gPyramidPosition) * glm::scale(gPyramidScale);
    glm::mat4 model2 = glm::translate(gPyramidPosition) * glm::scale(gPyramidScale);

    // camera/view transformation
    glm::mat4 view = gCamera.GetViewMatrix();

    // Creates a perspective projection
    glm::mat4 projection = glm::perspective(glm::radians(gCamera.Zoom), (GLfloat)WINDOW_WIDTH / (GLfloat)WINDOW_HEIGHT, 0.1f, 100.0f);

    // Retrieves and passes transform matrices to the Shader program
    GLint modelLoc = glGetUniformLocation(gProgramId, "model");
    GLint viewLoc = glGetUniformLocation(gProgramId, "view");
    GLint projLoc = glGetUniformLocation(gProgramId, "projection");

    glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
    glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));
    glUniformMatrix4fv(projLoc, 1, GL_FALSE, glm::value_ptr(projection));

    GLint model2Loc = glGetUniformLocation(gProgramId, "model");
    GLint view2Loc = glGetUniformLocation(gProgramId, "view");
    GLint proj2Loc = glGetUniformLocation(gProgramId, "projection");

    glUniformMatrix4fv(model2Loc, 1, GL_FALSE, glm::value_ptr(model));
    glUniformMatrix4fv(view2Loc, 1, GL_FALSE, glm::value_ptr(view));
    glUniformMatrix4fv(proj2Loc, 1, GL_FALSE, glm::value_ptr(projection));

    // Reference matrix uniforms from the pyramid Shader program for the cub color, light color, light position, and camera position
    GLint objectColorLoc = glGetUniformLocation(gProgramId, "objectColor");
    GLint lightColorLoc = glGetUniformLocation(gProgramId, "lightColor");
    GLint lightPositionLoc = glGetUniformLocation(gProgramId, "lightPos");

    GLint light2ColorLoc = glGetUniformLocation(gProgramId, "light2Color");
    GLint light2PositionLoc = glGetUniformLocation(gProgramId, "light2Pos");
    GLint viewPositionLoc = glGetUniformLocation(gProgramId, "viewPosition");

    // Pass color, light, and camera data to the pyramid Shader program's corresponding uniforms
    glUniform3f(objectColorLoc, gObjectColor.r, gObjectColor.g, gObjectColor.b);
    glUniform3f(lightColorLoc, gLightColor.r, gLightColor.g, gLightColor.b);
    glUniform3f(lightPositionLoc, gLightPosition.x, gLightPosition.y, gLightPosition.z);
    //glUniform3f(light2ColorLoc, g2LightColor.r, g2LightColor.g, g2LightColor.b);
    //glUniform3f(light2PositionLoc, g2LightPosition.x, g2LightPosition.y, g2LightPosition.z);
    const glm::vec3 cameraPosition = gCamera.Position;
    glUniform3f(viewPositionLoc, cameraPosition.x, cameraPosition.y, cameraPosition.z);

    GLint UVScaleLoc = glGetUniformLocation(gProgramId, "uvScale");
    glUniform2fv(UVScaleLoc, 1, glm::value_ptr(gUVScale));

    // bind textures on corresponding texture units
    glUniform1i(glGetUniformLocation(gProgramId, "uTexture"), 3);
    glActiveTexture(GL_TEXTURE0 + 3);
    glBindTexture(GL_TEXTURE_2D, gTextureId[3]);

    // Activate the vbo contained within the mesh's VAO

    // Draws the triangles
    glDrawElements(GL_TRIANGLES, gMesh.nIndices[1], GL_UNSIGNED_SHORT, NULL); // Draws the triangle

    //***********************switch**************************
    glUniform1i(glGetUniformLocation(gProgramId, "uTexture"), 0);
    //texture    
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, gTextureId[0]);

    //draw
    glBindVertexArray(gMesh.vao[0]);

    glDrawElements(GL_TRIANGLES, gMesh.nIndices[0], GL_UNSIGNED_SHORT, NULL); // Draws the triangle

//**********************glasses case**********************


    glUniform1i(glGetUniformLocation(gProgramId, "uTexture"), 2);
    //texture
    glActiveTexture(GL_TEXTURE0 + 2);
    glBindTexture(GL_TEXTURE_2D, gTextureId[2]);

    //draw glasses case
    glBindVertexArray(gMesh.vao[2]);

    glDrawElements(GL_TRIANGLES, gMesh.nIndices[2], GL_UNSIGNED_SHORT, NULL); // Draws the triangle

//*******************bottle*************************

    glUniform1i(glGetUniformLocation(gProgramId, "uTexture"), 1);
    //texture
    glActiveTexture(GL_TEXTURE0 + 1);
    glBindTexture(GL_TEXTURE_2D, gTextureId[1]);
    //draw bottle
    glBindVertexArray(gMesh.vao[3]);

    glDrawElements(GL_TRIANGLES, gMesh.nIndices[3], GL_UNSIGNED_SHORT, NULL); // Draws the triangle


    // LAMP: draw lamp
    //----------------
    glBindVertexArray(gMesh.vao[1]);
    glUseProgram(gLampProgramId);

    //Transform the smaller pyramid used as a visual que for the light source
    model = glm::translate(gLightPosition) * glm::scale(gLightScale);

    // Reference matrix uniforms from the Lamp Shader program
    modelLoc = glGetUniformLocation(gLampProgramId, "model");
    viewLoc = glGetUniformLocation(gLampProgramId, "view");
    projLoc = glGetUniformLocation(gLampProgramId, "projection");

    // Pass matrix data to the Lamp Shader program's matrix uniforms
    glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
    glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));
    glUniformMatrix4fv(projLoc, 1, GL_FALSE, glm::value_ptr(projection));


    glDrawArrays(GL_TRIANGLES, 0, gMesh.nIndices[1]);

    // Deactivate the Vertex Array Object and shader program
    glBindVertexArray(0);
    glUseProgram(0);

    // glfw: swap buffers and poll IO events (keys pressed/released, mouse moved etc.)
    glfwSwapBuffers(gWindow);    // Flips the the back buffer with the front buffer every frame.
}

/* 
* 
* OLD URender
* 
* To-Do: Delete after testing
* 
// Function called to render a frame
void URender()
{
    // Enable z-depth
    glEnable(GL_DEPTH_TEST);

    // Clear the frame and z buffers
    glClearColor(0.4f, 0.4f, 0.4f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);


    // 1. Scales the object by 2
    glm::mat4 scale = glm::scale(glm::vec3(2.0f, 2.0f, 2.0f));
    // 2. Rotates shape by .3 degrees in the y axis
    glm::mat4 rotation = glm::rotate(-0.3f, glm::vec3(0.0, 0.5f, 0.0f));
    // 3. Place object at the origin
    glm::mat4 translation = glm::translate(glm::vec3(0.0f, 0.0f, 0.0f));
    // Model matrix: transformations are applied right-to-left order
    glm::mat4 model = translation * rotation * scale;

    // camera/view transformation
    glm::mat4 view = gCamera.GetViewMatrix();



    // Set the shader to be used
    glUseProgram(gProgramId);


    // Retrieves and passes transform matrices to the Shader program
    GLint modelLoc = glGetUniformLocation(gProgramId, "model");
    GLint viewLoc = glGetUniformLocation(gProgramId, "view");
    GLint projLoc = glGetUniformLocation(gProgramId, "projection");

    glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
    glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));
    glUniformMatrix4fv(projLoc, 1, GL_FALSE, glm::value_ptr(projection));


    GLint UVScaleLoc = glGetUniformLocation(gProgramId, "uvScale");
    glUniform2fv(UVScaleLoc, 1, glm::value_ptr(gUVScale));


    // Activate the vbo contained within the mesh's VAO
    glBindVertexArray(gMesh.vao[1]);

    // Draws the triangles
    glDrawElements(GL_TRIANGLES, gMesh.nIndices[1], GL_UNSIGNED_SHORT, NULL); // Draws the triangle

    glBindVertexArray(gMesh.vao[0]);

    glDrawElements(GL_TRIANGLES, gMesh.nIndices[0], GL_UNSIGNED_SHORT, NULL); // Draws the triangle

    // Deactivate the Vertex Array Object
    glBindVertexArray(0);

    // glfw: swap buffers and poll IO events (keys pressed/released, mouse moved etc.)
    glfwSwapBuffers(gWindow);    // Flips the the back buffer with the front buffer every frame.
}

*/

// Implements the UCreateMesh function
void UCreateMesh(GLMesh& mesh)
{
    // Position and Color data

    //switch dock
    GLfloat switchVerts[] = {
        // Vertex Positions    //Normals           //texture cords

        //front panel

        0.0f,  0.0f, 0.0f,      -1.0f, 0.0f, 1.0f,  0.0f, 0.0f,    // 0, origin, bottom-front left corner
        0.75f, 0.0f, 0.0f,      1.0f, 0.0f, 1.0f,  1.0f, 0.0f,    // 1, bottom-front right corner
        0.0f, 0.0f, -0.1f,      -1.0f, 0.0f, 0.0f,  -1.0f, 1.0f,   // 2, bottom-back left corner
        0.75f, 0.0f, -0.1f,     1.0f, 0.0f, 0.0f,  -1.0f, 1.0f,  // 3, bottom-back right corner

        0.0f, 0.4f, 0.0f,       0.0f, 1.0f, 1.0f,  0.0f, 1.0f,    // 4, top-front left corner
        0.75f, 0.4f, 0.0f,      1.0f, 1.0f, 1.0f,  1.0f, 1.0f,    // 5, top-front right corner
        0.0f, 0.4f, -0.1f,      0.0f, 1.0f, 0.0f,  1.0f, 0.0f,    // 6, top-back left corner
        0.75f, 0.4f, -0.1f,     1.0f, 1.0f, 0.0f,  1.0f, 0.0f,    // 7, top-back right corner

        //horizontal panel

        // 2, bottom-front left
        // 3, bottom-front right
        0.0f, 0.0f, -0.2f,      0.0f, 1.0f, -1.0f,  1.0f, 0.0f,    // 8, bottom-back left
        0.75f, 0.0f, -0.2f,     0.0f, 1.0f, -1.0f,  1.0f, 0.0f,    // 9, bottom-back right

        0.0f, 0.1f, -0.1f,      0.0f, 1.0f, 0.0f,  1.0f, 0.0f,    // 10, top-front left corner
        0.75f, 0.1f, -0.1f,     0.0f, 1.0f, 0.0f,  1.0f, 0.0f,    // 11, top-front right corner
        0.0f, 0.1f, -0.2f,      0.0f, 1.0f, 0.0f,  1.0f, 0.0f,    // 12, top-back left corner
        0.75f, 0.1f, -0.2f,     0.0f, 1.0f, 0.0f,  1.0f, 0.0f,    // 13, top-back right corner

        //back pannel

        // 8, bottom-front left
        // 9, bottom-front right
        0.0f, 0.0f, -0.3f,      0.0f, 0.0f, -1.0f,  1.0f, 0.0f,    // 14, bottom-back left corner
        0.75f, 0.0f, -0.3f,     0.0f, 0.0f, -1.0f,  1.0f, 0.0f,    // 15, bottom-back right corner

        0.0f, 0.4f, -0.2f,      0.0f, 0.0f, -1.0f,  1.0f, 0.0f,    // 16, top-front left corner
        0.75f, 0.4f, -0.2f,     0.0f, 0.0f, -1.0f,  1.0f, 0.0f,    // 17, top-front right corner
        0.0f, 0.4f, -0.3f,      0.0f, 0.0f, -1.0f,  1.0f, 0.0f,    // 18, top-back left corner
        0.75f, 0.4f, -0.3f,     0.0f, 0.0f, -1.0f,  1.0f, 0.0f,    // 19, top-back right corner
    };
    GLfloat deskVerts[]{

        //desk mat
        -4.0f, 0.0f, 2.0f,     0.0f, 1.0f, 0.0f,    0.0f, 0.0f,     // 20, origin, bottom-front left corner
        0.9f, 0.0f, 1.5f,      0.0f, 1.0f, 0.0f,    0.0f, 1.0f,     // 21, bottom-front right corner
        -4.0f, 0.0f, -0.5f,    0.0f, 1.0f, 0.0f,    1.0f, 0.0f,     // 22, bottom-back left corner
        0.9f, 0.0f, -1.0f,     0.0f, 1.0f, 0.0f,    1.0f, 1.0f,     // 23, bottom-back right corner

    };

    GLfloat caseVerts[]{
        //front pannel
        0.15f, 0.0f, 0.15f,    0.0f, 0.0f, 1.0f,    0.0f, 0.0f, //0, bottom-front left
        0.85f, 0.0f, 0.2f,     1.0f, 0.0f, 1.0f,    1.0f, 0.0f, //1, bottom-front right
        0.15f, 0.2f, 0.15f,    0.0f, 1.0f, 1.0f,    0.0f, 1.0f, //2, top-front left
        0.85f, 0.2f, 0.20f,     1.0f, 1.0f, 1.0f,    1.0f, 1.0f, //3, top-front right

        //back pannel
        0.16f, 0.0f, 0.00f,     0.0f, 0.0f, 0.0f,    0.0f, 0.0f, //4, bottom-back left
        0.875f, 0.0f, 0.05f,     1.0f, 0.0f, 0.0f,    1.0f, 0.0f, //5, bottom-back right
        0.16f, 0.2f, 0.00f,     0.0f, 1.0f, 0.0f,    0.0f, 1.0f, //6, top-back left
        0.875f, 0.2f, 0.05f,     1.0f, 1.0f, 0.0f,    1.0f, 1.0f, //7, top-back right
    };

    GLfloat bottleVerts[]{
        0.05f,  0.0f, 0.0f,      0.0f, 0.0f, 0.0f,  0.0f, 0.0f,    // 0,  bottom-back left corner
        0.15f,  0.0f, 0.01f,     1.0f, 0.0f, 0.0f,  0.0f, 0.0f,    // 1,  bottom-back right corner
        0.05f,  0.225f, 0.0f,      0.0f, 1.0f, 0.0f,  0.0f, 0.0f,    // 2,  top-back left corner
        0.15f,  0.225f,  0.01f,    1.0f, 1.0f, 0.0f,  0.0f, 0.0f,    // 3,  top-back right corner

        0.05f,  0.0f, 0.1f,      0.0f, 0.0f, 1.0f,  0.0f, 0.0f,    // 4,  bottom-front left corner
        0.15f,  0.0f, 0.1f,      1.0f, 0.0f, 1.0f,  0.0f, 0.0f,    // 5,  bottom-front right corner
        0.05f,  0.225f, 0.1f,      0.0f, 1.0f, 1.0f,  0.0f, 0.0f,    // 6,  top-front left corner
        0.15f,  0.225f, 0.1f,      1.0f, 1.0f, 1.0f,  0.0f, 0.0f,    // 7,  top-front right corner

        0.1f,  0.3f, 0.05f,     1.0f, 0.0f, 0.0f,  0.0f, 0.0f,    // 8,  top point


    };

    // Index data to share position data
    GLushort indices[] = {
        //front-panel bottom
        0, 1, 2,
        1, 2, 3,
        //front-panel front
        0, 4, 5,
        0, 1, 5,
        //front-panel left
        0, 2, 6,
        0, 4, 6,
        //front-panel right
        1, 5, 7,
        1, 3, 7,
        //front-panel back
        2, 6, 7,
        2, 3, 7,
        //front-panel top
        4, 6, 7,
        4, 5, 7,

        //hz-panel bottom
        2, 8, 9,
        2, 3, 9,
        //hz-panel left
        2, 10, 12,
        2, 8, 12,
        //hz-panel right
        3, 11, 13,
        3, 9, 13,
        //hz-panel top
        10, 11, 13,
        10, 12, 13,

        //back-panel bottom
        8, 9, 15,
        8, 14, 15,
        //back-panel front
        8, 9, 17,
        8, 16, 17,
        //back-panel left
        8, 16, 18,
        8, 14, 18,
        //back-panel right
        9, 15, 19,
        9, 17, 19,
        //back-panel back
        14, 15, 19,
        14, 18, 19,
        //back-panel top
        16, 17, 19,
        16, 18, 19,
    };
    GLshort deskmatIndicies[] = {
        //desk mat
        0, 1, 3,
        0, 2, 3,

    };
    GLshort caseIndicies[] = {
        //front pannel
        0,1,2,
        1,2,3,
        //back pannel
        4,5,6,
        5,6,7,
        //left pannel
        0,2,4,
        2,4,6,
        //right pannel
        1,3,5,
        3,5,7,
        //bottom
        0,1,4,
        1,4,5,
        //top
        2,3,6,
        3,6,7,
    };

    GLshort bottleIndicies[] = {
        //back
        0,1,2,
        1,2,3,
        //front
        4,5,6,
        5,6,7,
        //left
        0,2,4,
        2,4,6,
        //right
        1,3,5,
        3,5,7,
        //bottom
        0,1,4,
        1,4,5,
        //top piece
        2,3,8,
        3,7,8,
        6,7,8,
        2,6,8,
    };

    const GLuint floatsPerVertex = 3;
    const GLuint floatsPerNormal = 3;
    const GLuint floatsPerTex = 2;


    //switch
    glGenVertexArrays(1, &mesh.vao[0]); // we can also generate multiple VAOs or buffers at the same time
    glBindVertexArray(mesh.vao[0]);

    // Create 4 buffers: first one for the vertex data; second one for the indices for both switch and deskmat
    glGenBuffers(2, &mesh.vbos[0]);
    glBindBuffer(GL_ARRAY_BUFFER, mesh.vbos[0]); // Activates the buffer
    glBufferData(GL_ARRAY_BUFFER, sizeof(switchVerts), switchVerts, GL_STATIC_DRAW); // Sends vertex or coordinate data to the GPU

    mesh.nIndices[0] = sizeof(indices) / sizeof(indices[0]);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, mesh.vbos[1]);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    // Strides between vertex coordinates is 6 (x, y, z, r, g, b, a). A tightly packed stride is 0.
    GLint stride = sizeof(float) * (floatsPerVertex + floatsPerNormal + floatsPerTex);// The number of floats before each

    // Create Vertex Attribute Pointers
    glVertexAttribPointer(0, floatsPerVertex, GL_FLOAT, GL_FALSE, stride, 0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, floatsPerNormal, GL_FLOAT, GL_FALSE, stride, (void*)(sizeof(float)* floatsPerVertex));
    glEnableVertexAttribArray(1);

    glVertexAttribPointer(2, floatsPerTex, GL_FLOAT, GL_FALSE, stride, (void*)(sizeof(float)* (floatsPerVertex + floatsPerNormal)));
    glEnableVertexAttribArray(2);


    //deskmat
    glGenVertexArrays(1, &mesh.vao[1]); //
    glBindVertexArray(mesh.vao[1]);

    // Create 2 buffers: first one for the vertex data; second one for the indices
    glGenBuffers(2, &mesh.vbos[2]);
    glBindBuffer(GL_ARRAY_BUFFER, mesh.vbos[2]); // Activates the buffer
    glBufferData(GL_ARRAY_BUFFER, sizeof(deskVerts), deskVerts, GL_STATIC_DRAW); // Sends vertex or coordinate data to the GPU

    mesh.nIndices[1] = sizeof(deskmatIndicies) / sizeof(deskmatIndicies[0]);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, mesh.vbos[3]);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(deskmatIndicies), deskmatIndicies, GL_STATIC_DRAW);

    glVertexAttribPointer(0, floatsPerVertex, GL_FLOAT, GL_FALSE, stride, 0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, floatsPerNormal, GL_FLOAT, GL_FALSE, stride, (void*)(sizeof(float)* floatsPerVertex));
    glEnableVertexAttribArray(1);

    glVertexAttribPointer(2, floatsPerTex, GL_FLOAT, GL_FALSE, stride, (void*)(sizeof(float)* (floatsPerVertex + floatsPerNormal)));
    glEnableVertexAttribArray(2);


    //glasses case
    glGenVertexArrays(1, &mesh.vao[2]); //
    glBindVertexArray(mesh.vao[2]);

    // Create 2 buffers: first one for the vertex data; second one for the indices
    glGenBuffers(2, &mesh.vbos[4]);
    glBindBuffer(GL_ARRAY_BUFFER, mesh.vbos[4]); // Activates the buffer
    glBufferData(GL_ARRAY_BUFFER, sizeof(caseVerts), caseVerts, GL_STATIC_DRAW); // Sends vertex or coordinate data to the GPU

    mesh.nIndices[2] = sizeof(caseIndicies) / sizeof(caseIndicies[0]);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, mesh.vbos[5]);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(caseIndicies), caseIndicies, GL_STATIC_DRAW);

    glVertexAttribPointer(0, floatsPerVertex, GL_FLOAT, GL_FALSE, stride, 0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, floatsPerNormal, GL_FLOAT, GL_FALSE, stride, (void*)(sizeof(float)* floatsPerVertex));
    glEnableVertexAttribArray(1);

    glVertexAttribPointer(2, floatsPerTex, GL_FLOAT, GL_FALSE, stride, (void*)(sizeof(float)* (floatsPerVertex + floatsPerNormal)));
    glEnableVertexAttribArray(2);


    //bottle
    glGenVertexArrays(1, &mesh.vao[3]); //
    glBindVertexArray(mesh.vao[3]);

    // Create 2 buffers: first one for the vertex data; second one for the indices
    glGenBuffers(2, &mesh.vbos[6]);
    glBindBuffer(GL_ARRAY_BUFFER, mesh.vbos[6]); // Activates the buffer
    glBufferData(GL_ARRAY_BUFFER, sizeof(bottleVerts), bottleVerts, GL_STATIC_DRAW); // Sends vertex or coordinate data to the GPU

    mesh.nIndices[3] = sizeof(bottleIndicies) / sizeof(bottleIndicies[0]);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, mesh.vbos[7]);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(bottleIndicies), bottleIndicies, GL_STATIC_DRAW);

    glVertexAttribPointer(0, floatsPerVertex, GL_FLOAT, GL_FALSE, stride, 0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, floatsPerNormal, GL_FLOAT, GL_FALSE, stride, (void*)(sizeof(float)* floatsPerVertex));
    glEnableVertexAttribArray(1);

    glVertexAttribPointer(2, floatsPerTex, GL_FLOAT, GL_FALSE, stride, (void*)(sizeof(float)* (floatsPerVertex + floatsPerNormal)));
    glEnableVertexAttribArray(2);
}

void UDestroyMesh(GLMesh& mesh)
{
    glDeleteVertexArrays(1, &mesh.vao[0]);
    glDeleteVertexArrays(1, &mesh.vao[1]);
    glDeleteVertexArrays(1, &mesh.vao[2]);
    glDeleteVertexArrays(1, &mesh.vao[3]);
    glDeleteBuffers(3, &mesh.vbos[0]);
    glDeleteBuffers(3, &mesh.vbos[1]);
    glDeleteBuffers(3, &mesh.vbos[2]);
    glDeleteBuffers(3, &mesh.vbos[3]);
    glDeleteBuffers(3, &mesh.vbos[4]);
    glDeleteBuffers(3, &mesh.vbos[5]);
    glDeleteBuffers(3, &mesh.vbos[6]);
    glDeleteBuffers(3, &mesh.vbos[7]);
}



/*Generate and load the texture*/
bool UCreateTexture(const char* filename, GLuint& textureId)
{
    int width, height, channels;
    unsigned char* image = stbi_load(filename, &width, &height, &channels, 0);
    if (image)
    {
        flipImageVertically(image, width, height, channels);

        glGenTextures(1, &textureId);
        glBindTexture(GL_TEXTURE_2D, textureId);

        // set the texture wrapping parameters
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
        // set texture filtering parameters
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

        if (channels == 3)
            glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB8, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, image);
        else if (channels == 4)
            glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, image);
        else
        {
            cout << "Not implemented to handle image with " << channels << " channels" << endl;
            return false;
        }

        glGenerateMipmap(GL_TEXTURE_2D);

        stbi_image_free(image);

        glBindTexture(GL_TEXTURE_2D, 0); // Unbind the texture

        return true;
    }

    // Error loading the image
    return false;
}


void UDestroyTexture(GLuint textureId)
{
    glGenTextures(1, &textureId);
}



// Implements the UCreateShaders function
bool UCreateShaderProgram(const char* vtxShaderSource, const char* fragShaderSource, GLuint& programId)
{
    // Compilation and linkage error reporting
    int success = 0;
    char infoLog[512];

    // Create a Shader program object.
    programId = glCreateProgram();

    // Create the vertex and fragment shader objects
    GLuint vertexShaderId = glCreateShader(GL_VERTEX_SHADER);
    GLuint fragmentShaderId = glCreateShader(GL_FRAGMENT_SHADER);

    // Retrive the shader source
    glShaderSource(vertexShaderId, 1, &vtxShaderSource, NULL);
    glShaderSource(fragmentShaderId, 1, &fragShaderSource, NULL);

    // Compile the vertex shader, and print compilation errors (if any)
    glCompileShader(vertexShaderId); // compile the vertex shader
    // check for shader compile errors
    glGetShaderiv(vertexShaderId, GL_COMPILE_STATUS, &success);
    if (!success)
    {
        glGetShaderInfoLog(vertexShaderId, 512, NULL, infoLog);
        std::cout << "ERROR::SHADER::VERTEX::COMPILATION_FAILED\n" << infoLog << std::endl;

        return false;
    }

    glCompileShader(fragmentShaderId); // compile the fragment shader
    // check for shader compile errors
    glGetShaderiv(fragmentShaderId, GL_COMPILE_STATUS, &success);
    if (!success)
    {
        glGetShaderInfoLog(fragmentShaderId, sizeof(infoLog), NULL, infoLog);
        std::cout << "ERROR::SHADER::FRAGMENT::COMPILATION_FAILED\n" << infoLog << std::endl;

        return false;
    }

    // Attached compiled shaders to the shader program
    glAttachShader(programId, vertexShaderId);
    glAttachShader(programId, fragmentShaderId);

    glLinkProgram(programId);   // links the shader program
    // check for linking errors
    glGetProgramiv(programId, GL_LINK_STATUS, &success);
    if (!success)
    {
        glGetProgramInfoLog(programId, sizeof(infoLog), NULL, infoLog);
        std::cout << "ERROR::SHADER::PROGRAM::LINKING_FAILED\n" << infoLog << std::endl;

        return false;
    }

    glUseProgram(programId);    // Uses the shader program

    return true;
}


void UDestroyShaderProgram(GLuint programId)
{
    glDeleteProgram(programId);
}

