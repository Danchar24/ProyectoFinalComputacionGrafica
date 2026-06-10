#define GLM_ENABLE_EXPERIMENTAL

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

//C++ standard libraries
#include <iostream>
#include <fstream>
#include <cmath>

#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include "stb_image.h"
#include "SOIL2/SOIL2.h"
#include "Shader.h"
#include "Camera.h"
#include "Model.h"
#include "Texture.h"
#include "Animation.h"
#include "Animator.h"

// Function prototypes
void KeyCallback(GLFWwindow* window, int key, int scancode, int action, int mode);
void MouseCallback(GLFWwindow* window, double xPos, double yPos);
void DoMovement();
void AnimationKeys();

// Window dimensions
const GLuint WIDTH = 1920, HEIGHT = 1000;
int SCREEN_WIDTH, SCREEN_HEIGHT;

// Camera
Camera  camera(glm::vec3(1.5f, 0.5f,3.0f), glm::vec3(0.0f, 1.0f, 0.0f), 270.0f);
GLfloat lastX = WIDTH / 2.0;
GLfloat lastY = HEIGHT / 2.0;
bool keys[1024];
bool firstMouse = true;

//Luces
glm::vec3 lightPos(0.0f, 0.0f, 0.0f);
bool active;

// Positions of the point lights
glm::vec3 pointLightPositions[] = {
	glm::vec3(0.0f,2.0f, 0.0f)
};

#define MAX_FRAMES 20
typedef struct _frame {
	float rotGato;
	float rotGatoInc;
	float gatoPosX;
	float gatoPosY;
	float gatoPosZ;
	float incX;
	float incY;
	float incZ;
	float headGato;
	float headIncGato;
	float FLegsGato;
	float FLegsIncGato;
	float BLegsGato;
	float BLegsIncGato;
	float tailGato;
	float tailIncGato;
	float inclinacionGato;
	float inclinacionIncGato;
} FRAME;

FRAME KeyFrame[MAX_FRAMES];
int FrameIndex = 0;
bool play = false;
int playIndex = 0;

float vertices[] = {
	 -0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,
		0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,
		0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,
		0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,
	   -0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,
	   -0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,

	   -0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f,
		0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f,
		0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f,
		0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f,
	   -0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f,
	   -0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f,

	   -0.5f,  0.5f,  0.5f, -1.0f,  0.0f,  0.0f,
	   -0.5f,  0.5f, -0.5f, -1.0f,  0.0f,  0.0f,
	   -0.5f, -0.5f, -0.5f, -1.0f,  0.0f,  0.0f,
	   -0.5f, -0.5f, -0.5f, -1.0f,  0.0f,  0.0f,
	   -0.5f, -0.5f,  0.5f, -1.0f,  0.0f,  0.0f,
	   -0.5f,  0.5f,  0.5f, -1.0f,  0.0f,  0.0f,

		0.5f,  0.5f,  0.5f,  1.0f,  0.0f,  0.0f,
		0.5f,  0.5f, -0.5f,  1.0f,  0.0f,  0.0f,
		0.5f, -0.5f, -0.5f,  1.0f,  0.0f,  0.0f,
		0.5f, -0.5f, -0.5f,  1.0f,  0.0f,  0.0f,
		0.5f, -0.5f,  0.5f,  1.0f,  0.0f,  0.0f,
		0.5f,  0.5f,  0.5f,  1.0f,  0.0f,  0.0f,

	   -0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,
		0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,
		0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,
		0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,
	   -0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,
	   -0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,

	   -0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,
		0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,
		0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,
		0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,
	   -0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,
	   -0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f
};

// === Animacion ciclo dia-noche ===
float sunAngle = 0.0f;
float sunSpeed = 0.2f;
float sunRadius = 10.0f;
bool dayNightCycle = true;
glm::vec3 sunPosition(0.0f);

// Intensidad luz puntual, se cambia con SPACE
glm::vec3 Light1 = glm::vec3(0);


// === Animaciones FBX (por esqueleto) ===
bool playFBX = false;
Animation* g_SteveAnim = nullptr;
Animator* g_SteveAnimator = nullptr;
float steveSpeed = 1.0f;
int steveEstado = 0;
float steveDir = 1.0f;
float stevePosX = 0.0f, stevePosY = 0.0f, stevePosZ = 0.0f;

//==Variables Animacion Abeja
Animation* g_BeeAnim = nullptr;
Animator* g_BeeAnimator = nullptr;
float beeMoveTime = 0.0f;
float beeSpeed = 1.0f;
int beeEstado = 0;
bool beeWaiting = false;
float beeWaitTime = 0.0f;
float beeWaitDuration = 2.0f; // segundos que se queda quieta
float beerot = 0.0f;

glm::vec3 beePos = glm::vec3(0.0f, 2.0f, 8.0f);
glm::vec3 beePointA = glm::vec3(0.0f, 2.5f, 8.0f);
glm::vec3 beePointB = glm::vec3(8.0f, 2.5f, 0.0f);
glm::vec3 beePointC = glm::vec3(0.0f, 2.5f, -10.0f);

#define MAX_FRAMES 16
int i_max_steps = 140;
int i_curr_steps = 0;

//AnimacionCofre
Animation* g_ChestAnim = nullptr;
Animator* g_ChestAnimator = nullptr;
bool chestPlaying = true;

//Aniamcion personaje
Animation* g_CharacterAnim = nullptr;
Animator* g_CharacterAnimator = nullptr;

//Variables de luz
bool redSpotOn = true;
bool blueSpotOn = true;

// Deltatime
GLfloat deltaTime = 0.0f;	// Time between current frame and last frame
GLfloat lastFrame = 0.0f;  	// Time of last frame


//Animacion Fox
bool foxWalk = false;
bool foxJump = false;

float foxAnimTime = 0.0f;
float foxJumpTime = 0.0f;

glm::vec3 foxPos = glm::vec3(-5.0f, 0.15f, -3.0f);
float foxSpeed = 0.5f;
float foxDir = 1.0f;
float foxRotation = 0.0f;
int foxEstado = 0;
float foxStartZ = -5.0f;
float foxEndZ = 0.0f;
glm::vec3 foxPointA = glm::vec3(-5.0f, 0.15f, -3.0f);
glm::vec3 foxPointB = glm::vec3(-5.0f, 0.15f, 0.0f);
glm::vec3 foxPointC = glm::vec3(1.0f, 0.15f, 0.0f);
glm::vec3 foxPointD = glm::vec3(1.0f, 0.15f, -3.0f);

int main()
{
	// Inicializacion de GLFW y creacion de ventana
	glfwInit();
	GLFWwindow* window = glfwCreateWindow(WIDTH, HEIGHT, "Extraordinario CG", nullptr, nullptr);

	if (nullptr == window)
	{
		std::cout << "Failed to create GLFW window" << std::endl;
		glfwTerminate();

		return EXIT_FAILURE;
	}

	glfwMakeContextCurrent(window);

	glfwGetFramebufferSize(window, &SCREEN_WIDTH, &SCREEN_HEIGHT);

	// Set the required callback functions
	glfwSetKeyCallback(window, KeyCallback);
	glfwSetCursorPosCallback(window, MouseCallback);
	glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

	// Set this to true so GLEW knows to use a modern approach to retrieving function pointers and extensions
	glewExperimental = GL_TRUE;
	// Initialize GLEW to setup the OpenGL Function pointers
	if (GLEW_OK != glewInit())
	{
		std::cout << "Failed to initialize GLEW" << std::endl;
		return EXIT_FAILURE;
	}

	// Define the viewport dimensions
	glViewport(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT);

	// === Carga de shaders ===
	Shader lightingShader("Shader/lighting.vs", "Shader/lighting.frag");
	Shader lampShader("Shader/lamp.vs", "Shader/lamp.frag");
	Shader skyboxShader("Shader/SkyBox.vs", "Shader/SkyBox.frag");


	// === Carga de modelos ===

	//Model Aldea
	Model Aldea((char*)"ModelsExtra/Floor2.obj");

	//Modelo Arbol
	Model tree((char*)"ModelsExtra/Tree/Tree.obj");
	//Modelo Casa
	Model Casa((char*)"ModelsExtra/Casa/Casa.fbx");
	//Modelo Lamparas
	Model Lamparas((char*)"ModelsExtra/Lamparas.fbx");
	//Modelo Porteria
	Model Extra1((char*)"ModelsExtra/extra1.fbx");
	//Model Extra2((char*)"ModelsExtra/extra2.fbx");

	//Model Steve
	Model Steve((char*)"ModelsExtra/Steve/steveAnimated.fbx");
	g_SteveAnim = new Animation("ModelsExtra/Steve/steveAnimated.fbx", &Steve);
	g_SteveAnimator = new Animator(g_SteveAnim);
	g_SteveAnimator->Reset();

	//Modelo Abeja
	Model Bee((char*)"ModelsExtra/Bee/Abeja.fbx");

	g_BeeAnim = new Animation("ModelsExtra/Bee/Abeja.fbx", &Bee);
	g_BeeAnimator = new Animator(g_BeeAnim);
	g_BeeAnimator->Reset();

	//Modelo Cofre
	Model Chest((char*)"ModelsExtra/cofre/Cofre.fbx");

	g_ChestAnim = new Animation("ModelsExtra/cofre/Cofre.fbx", &Chest);
	g_ChestAnimator = new Animator(g_ChestAnim);
	g_ChestAnimator->Reset();

	//Modelo Personaje
	Model Character((char*)"ModelsExtra/Personaje.fbx");

	g_CharacterAnim = new Animation("ModelsExtra/Personaje.fbx", &Character);
	g_CharacterAnimator = new Animator(g_CharacterAnim);
	g_CharacterAnimator->Reset();

	//Modelos Zorro
	Model foxHead((char*)"ModelsExtra/Zorro/cabeza.obj");
	Model foxBody((char*)"ModelsExtra/Zorro/cuerpo.obj");
	Model foxTail((char*)"ModelsExtra/Zorro/cola.obj");

	Model foxLegRF((char*)"ModelsExtra/Zorro/pataDerDelante.obj");
	Model foxLegRB((char*)"ModelsExtra/Zorro/pataDerDetras.obj");

	Model foxLegLF((char*)"ModelsExtra/Zorro/pataIzqDelante.obj");
	Model foxLegLB((char*)"ModelsExtra/Zorro/pataIzqDetras.obj");

	// Vertices skybox
	GLfloat skyboxVertices[] = {
		// Positions
		-1.0f,  1.0f, -1.0f,
		-1.0f, -1.0f, -1.0f,
		1.0f, -1.0f, -1.0f,
		1.0f, -1.0f, -1.0f,
		1.0f,  1.0f, -1.0f,
		-1.0f,  1.0f, -1.0f,

		-1.0f, -1.0f,  1.0f,
		-1.0f, -1.0f, -1.0f,
		-1.0f,  1.0f, -1.0f,
		-1.0f,  1.0f, -1.0f,
		-1.0f,  1.0f,  1.0f,
		-1.0f, -1.0f,  1.0f,

		1.0f, -1.0f, -1.0f,
		1.0f, -1.0f,  1.0f,
		1.0f,  1.0f,  1.0f,
		1.0f,  1.0f,  1.0f,
		1.0f,  1.0f, -1.0f,
		1.0f, -1.0f, -1.0f,

		-1.0f, -1.0f,  1.0f,
		-1.0f,  1.0f,  1.0f,
		1.0f,  1.0f,  1.0f,
		1.0f,  1.0f,  1.0f,
		1.0f, -1.0f,  1.0f,
		-1.0f, -1.0f,  1.0f,

		-1.0f,  1.0f, -1.0f,
		1.0f,  1.0f, -1.0f,
		1.0f,  1.0f,  1.0f,
		1.0f,  1.0f,  1.0f,
		-1.0f,  1.0f,  1.0f,
		-1.0f,  1.0f, -1.0f,

		-1.0f, -1.0f, -1.0f,
		-1.0f, -1.0f,  1.0f,
		1.0f, -1.0f, -1.0f,
		1.0f, -1.0f, -1.0f,
		-1.0f, -1.0f,  1.0f,
		1.0f, -1.0f,  1.0f
	};

	GLuint indices[] =
	{  // Note that we start from 0!
		0,1,2,3,
		4,5,6,7,
		8,9,10,11,
		12,13,14,15,
		16,17,18,19,
		20,21,22,23,
		24,25,26,27,
		28,29,30,31,
		32,33,34,35
	};

	// First, set the container's VAO (and VBO)
	GLuint VBO, VAO, EBO;
	glGenVertexArrays(1, &VAO);
	glGenBuffers(1, &VBO);
	glGenBuffers(1, &EBO);


	glBindVertexArray(VAO);
	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);


	// Position attribute
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(GLfloat), (GLvoid*)0);
	glEnableVertexAttribArray(0);
	// normal attribute
	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
	glEnableVertexAttribArray(1);

	// Set texture units
	lightingShader.Use();
	glUniform1i(glGetUniformLocation(lightingShader.Program, "Material.difuse"), 0);
	glUniform1i(glGetUniformLocation(lightingShader.Program, "Material.specular"), 1);


	// Desactiva el difuminado y fuerza los píxeles cuadrados (Estilo Minecraft)
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

	//Skybox
	GLuint skyboxVBO, skyboxVAO;
	glGenVertexArrays(1, &skyboxVAO);
	glGenBuffers(1, &skyboxVBO);
	glBindVertexArray(skyboxVAO);
	glBindBuffer(GL_ARRAY_BUFFER, skyboxVBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(skyboxVertices), &skyboxVertices, GL_STATIC_DRAW);
	glEnableVertexAttribArray(0);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(GLfloat), (GLvoid*)0);

	// Load textures
	vector < const GLchar*> faces;
	faces.push_back("SkyBox/right.jpg");
	faces.push_back("SkyBox/left.jpg");
	faces.push_back("SkyBox/top.jpg");
	faces.push_back("SkyBox/bottom.jpg");
	faces.push_back("SkyBox/back.jpg");
	faces.push_back("SkyBox/front.jpg");

	GLuint cubemapTexture = TextureLoading::LoadCubemap(faces);


	glm::mat4 projection = glm::perspective(camera.GetZoom(), (GLfloat)SCREEN_WIDTH / (GLfloat)SCREEN_HEIGHT, 0.1f, 100.0f);

	// === Loop para renderizar la escena ===
	while (!glfwWindowShouldClose(window))
	{

		// Calculate deltatime of current frame
		GLfloat currentFrame = glfwGetTime();
		deltaTime = currentFrame - lastFrame;
		lastFrame = currentFrame;

		sunPosition = glm::vec3(0.0f, 10.0f, 0.0f);
		float dayFactor = 0.5f;

		// Dirección de la luz hacia abajo
		glm::vec3 sunDir = glm::vec3(0.0f, -1.0f, 0.0f);

		// Check if any events have been activiated (key pressed, mouse moved etc.) and call corresponding response functions
		glfwPollEvents();
		DoMovement();
		AnimationKeys();


		// Clear the colorbuffer

		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		// OpenGL options
		glEnable(GL_DEPTH_TEST);


		glm::mat4 modelTemp = glm::mat4(1.0f); //Temp

		
		// Use corresponding shader when setting uniforms/drawing objects
		lightingShader.Use();


		glUniform1i(glGetUniformLocation(lightingShader.Program, "diffuse"), 0);
		//glUniform1i(glGetUniformLocation(lightingShader.Program, "specular"),1);

		GLint viewPosLoc = glGetUniformLocation(lightingShader.Program, "viewPos");
		glUniform3f(viewPosLoc, camera.GetPosition().x, camera.GetPosition().y, camera.GetPosition().z);

		// === Directional light (sun/moon) ===
		// Sunlight color shifts: warm orange near horizon, white at noon
		glm::vec3 noonColor = glm::vec3(1.0f, 1.0f, 1.0f);//glm::vec3(0.1f, 0.1f, 0.1f);   // bright daylight

		glm::vec3 sunColor = noonColor;

		// Night ambient/diffuse values (cool, dim moonlight)
		glm::vec3 nightAmbient = glm::vec3(1.0f, 1.0f, 1.0f);//glm::vec3(1.0f, 0.0f, 0.0f);
		glm::vec3 nightDiffuse = glm::vec3(0.08f, 0.08f, 0.2f);

		// Interpolate between night and day depending on dayFactor
		glm::vec3 ambient = glm::mix(nightAmbient, sunColor * 0.4f, dayFactor);
		glm::vec3 diffuse = glm::mix(nightDiffuse, sunColor * 0.8f, dayFactor);
		glm::vec3 specular = glm::mix(glm::vec3(0.1f), sunColor * 0.5f, dayFactor);

		glUniform3f(glGetUniformLocation(lightingShader.Program, "dirLight.direction"), sunDir.x, sunDir.y, sunDir.z);
		glUniform3f(glGetUniformLocation(lightingShader.Program, "dirLight.ambient"), ambient.x, ambient.y, ambient.z);
		glUniform3f(glGetUniformLocation(lightingShader.Program, "dirLight.diffuse"), diffuse.x, diffuse.y, diffuse.z);
		glUniform3f(glGetUniformLocation(lightingShader.Program, "dirLight.specular"), specular.x, specular.y, specular.z);


		// Set material properties
		glUniform1f(glGetUniformLocation(lightingShader.Program, "material.shininess"), 5.0f);


		// Create camera transformations
		glm::mat4 view;
		view = camera.GetViewMatrix();

		// Get the uniform locations
		GLint modelLoc = glGetUniformLocation(lightingShader.Program, "model");
		GLint viewLoc = glGetUniformLocation(lightingShader.Program, "view");
		GLint projLoc = glGetUniformLocation(lightingShader.Program, "projection");

		// Pass the matrices to the shader
		glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));
		glUniformMatrix4fv(projLoc, 1, GL_FALSE, glm::value_ptr(projection));


		glm::mat4 model(1);
		glUniform1i(glGetUniformLocation(lightingShader.Program, "useBones"), 0);

		view = camera.GetViewMatrix();
		model = glm::mat4(1);
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		Aldea.Draw(lightingShader);

		model = modelTemp;
		model = glm::mat4(1);
		model = glm::translate(model, glm::vec3(0, 0, 8));
		model = glm::scale(model, glm::vec3(2.0f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		tree.Draw(lightingShader);

		model = modelTemp;
		model = glm::mat4(1);
		model = glm::translate(model, glm::vec3(8, 0, 0));
		model = glm::scale(model, glm::vec3(2.0f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		tree.Draw(lightingShader);

		model = modelTemp;
		model = glm::mat4(1);
		model = glm::translate(model, glm::vec3(-8, 0, 0));
		model = glm::scale(model, glm::vec3(2.0f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		tree.Draw(lightingShader);

		model = modelTemp;
		model = glm::mat4(1);
		model = glm::translate(model, glm::vec3(0, 0, -10));
		model = glm::scale(model, glm::vec3(2.0f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		tree.Draw(lightingShader);

		model = modelTemp;
		model = glm::mat4(1);
		model = glm::translate(model, glm::vec3(0, 0, -15));
		model = glm::scale(model, glm::vec3(2.0f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		tree.Draw(lightingShader);

		model = modelTemp;
		model = glm::mat4(1);
		model = glm::translate(model, glm::vec3(0, 0, -20));
		model = glm::scale(model, glm::vec3(2.0f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		tree.Draw(lightingShader);
		

		model = modelTemp;
		model = glm::mat4(1);
		model = glm::translate(model, glm::vec3(-15.0f, 0.0f, 0.0f));
		model = glm::scale(model, glm::vec3(2.0f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		tree.Draw(lightingShader);


		model = glm::mat4(1);
		model = glm::translate(model, glm::vec3(10, 0, -10));
		model = glm::scale(model, glm::vec3(4.0f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		Casa.Draw(lightingShader);

		model = glm::mat4(1);
		model = glm::translate(model, glm::vec3(-3.0f, 0.2f, -10.0f));
		model = glm::scale(model, glm::vec3(0.50f));
		model = glm::rotate(model, glm::radians(90.0f), glm::vec3(0.0f, 1.0f, 0.0f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		Extra1.Draw(lightingShader);

		model = glm::mat4(1);
		model = glm::translate(model, glm::vec3(-18.0f, 0.2f, -12.0f));
		model = glm::scale(model, glm::vec3(0.50f));
		model = glm::rotate(model, glm::radians(-90.0f), glm::vec3(0.0f, 1.0f, 0.0f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		Extra1.Draw(lightingShader);

		glm::vec3 posicionesLamparas[] = {
	    glm::vec3(0.0f,  0.0f, -4.0f),  // Lámpara 1
	    glm::vec3(5.0f,  0.0f, -4.0f),  // Lámpara 2
	    glm::vec3(10.0f, 0.0f, -4.0f),  // Lámpara 3
	    glm::vec3(15.0f, 0.0f, -4.0f),   // Lámpara 4
		glm::vec3(-3.5f, 0.0f, 4.0f)   // Lámpara 5
		};

		// Dibujo de las lamparas
		for (unsigned int i = 0; i < 5; i++) {
			glm::mat4 model = glm::mat4(1.0f);

			// Se traslada cada lámpara a su respectiva posición del arreglo
			model = glm::translate(model, posicionesLamparas[i]);
			model = glm::rotate(model, glm::radians(-90.0f), glm::vec3(1.0f, 0.0f, 0.0f));
			model = glm::scale(model, glm::vec3(0.6f, 0.6f, 0.6f));
			// Matriz model al shader
			glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
			//shader.setMat4("model", model);
			Lamparas.Draw(lightingShader);
		}

		// === Animación del zorro ===
		float foxLegAngle = 0.0f;
		float foxTailAngle = 0.0f;
		float foxBodyY = 0.0f;

		if (foxWalk)
		{
			foxAnimTime += deltaTime;
			//Se aplican funciones seno a las patas y cola
			foxLegAngle = sin(foxAnimTime * 8.0f) * 1.0f;
			foxTailAngle = sin(foxAnimTime * 6.0f) * 5.0f;

			if (foxEstado == 0) // A → B, avanzar en Z
			{
				foxPos.z += foxSpeed * deltaTime;
				foxRotation = 0.0f;

				if (foxPos.z >= foxPointB.z)
				{
					foxPos.z = foxPointB.z;
					foxEstado = 1;
				}
			}
			else if (foxEstado == 1) // B → C, avanzar en X
			{
				foxPos.x += foxSpeed * deltaTime;
				foxRotation = 90.0f;

				if (foxPos.x >= foxPointC.x)
				{
					foxPos.x = foxPointC.x;
					foxEstado = 2;
				}
			}
			else if (foxEstado == 2) // C → D, regresar en Z
			{
				foxPos.z -= foxSpeed * deltaTime;
				foxRotation = 180.0f;

				if (foxPos.z <= foxPointD.z)
				{
					foxPos.z = foxPointD.z;
					foxEstado = 3;
				}
			}
			else if (foxEstado == 3) // D → A, regresar en X
			{
				foxPos.x -= foxSpeed * deltaTime;
				foxRotation = -90.0f;

				if (foxPos.x <= foxPointA.x)
				{
					foxPos.x = foxPointA.x;
					foxEstado = 0;
					foxWalk = false;
				}
			}
		}

		if (foxJump)
		{
			foxJumpTime += deltaTime;
			//Se aplica movimiento a la cola y se define el salto
			foxBodyY = sin(foxJumpTime * 3.1416f) * 1.0f;
			foxTailAngle = -5.0f;

			if (foxJumpTime >= 1.0f)
			{
				foxJump = false;
				foxJumpTime = 0.0f;
				foxBodyY = 0.0f;
			}
		}
		//Tranformacion de la base del zorro
		glm::mat4 foxBase = glm::mat4(1.0f);
		foxBase = glm::translate(foxBase, glm::vec3(foxPos.x, foxPos.y + foxBodyY, foxPos.z));
		foxBase = glm::rotate(foxBase, glm::radians(foxRotation), glm::vec3(0.0f, 1.0f, 0.0f));
		foxBase = glm::scale(foxBase, glm::vec3(0.1f));

		// Cuerpo
		model = foxBase;
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		//model = glm::translate(model, glm::vec3(0.0f, -0.20f, 0.0f));
		foxBody.Draw(lightingShader);

		// Cabeza
		model = foxBase;
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		//model = glm::translate(model, glm::vec3(0.0f, -0.20f, 0.0f));
		foxHead.Draw(lightingShader);
		
		// Cola
		model = foxBase;
		model = glm::rotate(model, glm::radians(foxTailAngle), glm::vec3(0.0f, 1.0f, 0.0f));
		//model = glm::translate(model, glm::vec3(0.0f, -0.20f, 0.0f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		foxTail.Draw(lightingShader);

		// Pata derecha delantera
		model = foxBase;
		model = glm::rotate(model, glm::radians(foxLegAngle), glm::vec3(1.0f, 0.50f, 0.0f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		foxLegRF.Draw(lightingShader);

		// Pata izquierda trasera
		model = foxBase;
		model = glm::rotate(model, glm::radians(foxLegAngle), glm::vec3(1.0f, 0.50f, 0.0f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		foxLegLB.Draw(lightingShader);

		// Pata izquierda delantera
		model = foxBase;
		model = glm::rotate(model, glm::radians(-foxLegAngle), glm::vec3(1.0f, 0.50f, 0.0f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		foxLegLF.Draw(lightingShader);

		// Pata derecha trasera
		model = foxBase;
		model = glm::rotate(model, glm::radians(-foxLegAngle), glm::vec3(1.0f, 0.50f, 0.0f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		foxLegRB.Draw(lightingShader);

		// === Animacion de Steve caminando ===
		model = modelTemp;
		if (playFBX)
		{
			// Maquina estados
			if (steveEstado == 0) // Estado 0: Caminando hacia adelante
			{
				g_SteveAnimator->UpdateAnimation(deltaTime);
				stevePosZ += steveDir * steveSpeed * deltaTime;

				if (stevePosZ >= 2.8f)
				{
					stevePosZ = 2.8f;   
					steveDir = -1.0f;
					steveEstado = 1;    
				}
			}
			else if (steveEstado == 1) // Estado 1: Regresando al origen
			{
				g_SteveAnimator->UpdateAnimation(deltaTime);
				stevePosZ += steveDir * steveSpeed * deltaTime;

				if (stevePosZ <= 0.0f)
				{
					stevePosZ = 0.0f;    
					steveEstado = 2;     
					playFBX = false;
				}
			}

			glUniform1i(glGetUniformLocation(lightingShader.Program, "useBones"), 1);
			model = glm::translate(model, glm::vec3(2.0f + stevePosX, 0.1f + stevePosY, 0.0f + stevePosZ));
			if (steveEstado == 1)
				model = glm::rotate(model, glm::radians(180.0f), glm::vec3(0.0f, 1.0f, 0.0f));
			model = glm::scale(model, glm::vec3(0.05f));
			const auto& transforms = g_SteveAnimator->GetFinalBoneMatrices();
			for (int i = 0; i < (int)transforms.size(); i++)
			{
				string uniformName = "finalBonesMatrices[" + to_string(i) + "]";
				glUniformMatrix4fv(
					glGetUniformLocation(lightingShader.Program, uniformName.c_str()),
					1, GL_FALSE, glm::value_ptr(transforms[i])
				);
			}
		}
		else
		{
			glUniform1i(glGetUniformLocation(lightingShader.Program, "useBones"), 0);
			model = glm::translate(model, glm::vec3(2.0f + stevePosX, 0.1f + stevePosY, 0.0f + stevePosZ));
			model = glm::rotate(model, glm::radians(-90.0f), glm::vec3(1.0f, 0.0f, 0.0f));
			model = glm::scale(model, glm::vec3(0.05f));
		}
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		Steve.Draw(lightingShader);

		glUniform1i(glGetUniformLocation(lightingShader.Program, "useBones"), 0);

		// === Animacion de Abeja ===

		// Movimiento de la abeja
		g_BeeAnimator->UpdateAnimation(deltaTime);

		glm::vec3 beeTarget;

		if (beeEstado == 0)
			beeTarget = beePointB;

		else if (beeEstado == 1)
			beeTarget = beePointC;
		    
		else
			beeTarget = beePointA;

		if (beeWaiting)
		{
			beeWaitTime += deltaTime;

			if (beeWaitTime >= beeWaitDuration)
			{
				beeWaiting = false;
				beeWaitTime = 0.0f;

				beeEstado++;
				if (beeEstado > 2)
					beeEstado = 0;
			}
		}
		else
		{
			glm::vec3 dir = beeTarget - beePos;
			float dist = glm::length(dir);

			if (dist > 0.05f)
			{
				dir = glm::normalize(dir);
				beerot = glm::degrees(atan2(dir.x, dir.z));
				beePos += dir * beeSpeed * deltaTime;
			}
			else
			{
				beeWaiting = true;
				beeWaitTime = 0.0f;
			}
		}

		// Pequeño movimiento vertical para simular vuelo
		float beeFloat = sin(glfwGetTime() * 5.0f) * 0.15f;

		// Dibujo de la Abeja

		glUniform1i(
			glGetUniformLocation(lightingShader.Program, "useBones"),
			1
		);

		model = glm::mat4(1.0f);

		model = glm::translate(
			model,
			glm::vec3(
				beePos.x,
				beePos.y + beeFloat,
				beePos.z
			)
		);

		model = glm::rotate(
			model,
			glm::radians(beerot-90.0f),
			glm::vec3(0.0f, 1.0f, 0.0f)
		);

		model = glm::scale(
			model,
			glm::vec3(0.001f)
		);

		const auto& transforms =
			g_BeeAnimator->GetFinalBoneMatrices();

		for (int i = 0; i < (int)transforms.size(); i++)
		{
			string uniformName =
				"finalBonesMatrices[" + to_string(i) + "]";

			glUniformMatrix4fv(
				glGetUniformLocation(
					lightingShader.Program,
					uniformName.c_str()
				),
				1,
				GL_FALSE,
				glm::value_ptr(transforms[i])
			);
		}

		glUniformMatrix4fv(
			modelLoc,
			1,
			GL_FALSE,
			glm::value_ptr(model)
		);

		Bee.Draw(lightingShader);

		glUniform1i(
			glGetUniformLocation(lightingShader.Program, "useBones"),
			0
		);

		//====Animacion Cofre

		if (chestPlaying)
		{
			g_ChestAnimator->UpdateAnimation(deltaTime);
		}

		glUniform1i(glGetUniformLocation(lightingShader.Program, "useBones"), 1);

		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(-3.0f, 0.2f, 4.0f));
		model = glm::scale(model, glm::vec3(0.002f));

		const auto& chestTransforms = g_ChestAnimator->GetFinalBoneMatrices();

		for (int i = 0; i < (int)chestTransforms.size(); i++)
		{
			string uniformName = "finalBonesMatrices[" + to_string(i) + "]";

			glUniformMatrix4fv(
				glGetUniformLocation(lightingShader.Program, uniformName.c_str()),
				1,
				GL_FALSE,
				glm::value_ptr(chestTransforms[i])
			);
		}

		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));

		Chest.Draw(lightingShader);

		glUniform1i(glGetUniformLocation(lightingShader.Program, "useBones"), 0);


		// === Personaje animado fijo ===
		g_CharacterAnimator->UpdateAnimation(deltaTime);

		glUniform1i(glGetUniformLocation(lightingShader.Program, "useBones"), 1);

		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(-3.0f, -0.09f, -5.0f));
		model = glm::scale(model, glm::vec3(0.002f));

		const auto& characterTransforms = g_CharacterAnimator->GetFinalBoneMatrices();

		for (int i = 0; i < (int)characterTransforms.size(); i++)
		{
			string uniformName = "finalBonesMatrices[" + to_string(i) + "]";

			glUniformMatrix4fv(
				glGetUniformLocation(lightingShader.Program, uniformName.c_str()),
				1,
				GL_FALSE,
				glm::value_ptr(characterTransforms[i])
			);
		}

		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));

		Character.Draw(lightingShader);

		glUniform1i(glGetUniformLocation(lightingShader.Program, "useBones"), 0);



		//

		glm::vec3 targetCharacter = glm::vec3(-3.0f, 1.0f, -5.0f);

		// Spotlight roja

		glm::vec3 redSpotPos = targetCharacter + glm::vec3(-1.0f, 1.5f, 1.0f);
		glm::vec3 redSpotDir = glm::normalize(targetCharacter - redSpotPos);

		glUniform3f(glGetUniformLocation(lightingShader.Program, "spotLights[0].position"),redSpotPos.x, redSpotPos.y, redSpotPos.z);
		glUniform3f(glGetUniformLocation(lightingShader.Program, "spotLights[0].direction"),redSpotDir.x, redSpotDir.y, redSpotDir.z);

		glUniform1f(glGetUniformLocation(lightingShader.Program, "spotLights[0].cutOff"),glm::cos(glm::radians(12.5f)));
		glUniform1f(glGetUniformLocation(lightingShader.Program, "spotLights[0].outerCutOff"),glm::cos(glm::radians(20.0f)));
		glUniform1f(glGetUniformLocation(lightingShader.Program, "spotLights[0].constant"), 1.0f);
		glUniform1f(glGetUniformLocation(lightingShader.Program, "spotLights[0].linear"), 0.09f);
		glUniform1f(glGetUniformLocation(lightingShader.Program, "spotLights[0].quadratic"), 0.032f);
		glUniform3f(glGetUniformLocation(lightingShader.Program, "spotLights[0].ambient"),redSpotOn ? 0.05f : 0.0f, 0.0f, 0.0f);
		glUniform3f(glGetUniformLocation(lightingShader.Program, "spotLights[0].diffuse"),redSpotOn ? 3.0f : 0.0f, 0.0f, 0.0f);
		glUniform3f(glGetUniformLocation(lightingShader.Program, "spotLights[0].specular"),redSpotOn ? 1.0f : 0.0f, 0.0f, 0.0f);

		// Spotlight azul
		glm::vec3 blueSpotPos = targetCharacter + glm::vec3(1.0f, 1.5f, 1.0f);
		glm::vec3 blueSpotDir = glm::normalize(targetCharacter - blueSpotPos);

		glUniform3f(glGetUniformLocation(lightingShader.Program, "spotLights[1].position"),blueSpotPos.x, blueSpotPos.y, blueSpotPos.z);
		glUniform3f(glGetUniformLocation(lightingShader.Program, "spotLights[1].direction"),blueSpotDir.x, blueSpotDir.y, blueSpotDir.z);

		glUniform1f(glGetUniformLocation(lightingShader.Program, "spotLights[1].cutOff"),glm::cos(glm::radians(12.5f)));
		glUniform1f(glGetUniformLocation(lightingShader.Program, "spotLights[1].outerCutOff"),glm::cos(glm::radians(20.0f)));
		glUniform1f(glGetUniformLocation(lightingShader.Program, "spotLights[1].constant"), 1.0f);
		glUniform1f(glGetUniformLocation(lightingShader.Program, "spotLights[1].linear"), 0.09f);
		glUniform1f(glGetUniformLocation(lightingShader.Program, "spotLights[1].quadratic"), 0.032f);
		glUniform3f(glGetUniformLocation(lightingShader.Program, "spotLights[1].ambient"),0.0f, 0.0f, blueSpotOn ? 0.05f : 0.0f);
		glUniform3f(glGetUniformLocation(lightingShader.Program, "spotLights[1].diffuse"),0.0f, 0.0f, blueSpotOn ? 3.0f : 0.0f);
		glUniform3f(glGetUniformLocation(lightingShader.Program, "spotLights[1].specular"),0.0f, 0.0f, blueSpotOn ? 1.0f : 0.0f);



		// Also draw the lamp object, again binding the appropriate shader
		lampShader.Use();
		// Get location objects for the matrices on the lamp shader (these could be different on a different shader)
		modelLoc = glGetUniformLocation(lampShader.Program, "model");
		viewLoc = glGetUniformLocation(lampShader.Program, "view");
		projLoc = glGetUniformLocation(lampShader.Program, "projection");

		// Set matrices
		glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));
		glUniformMatrix4fv(projLoc, 1, GL_FALSE, glm::value_ptr(projection));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		glBindVertexArray(0);

		// === Dibujo del skybox ===
		glDepthFunc(GL_LEQUAL);
		skyboxShader.Use();
		view = glm::mat4(glm::mat3(camera.GetViewMatrix()));
		glUniformMatrix4fv(glGetUniformLocation(skyboxShader.Program, "view"), 1, GL_FALSE, glm::value_ptr(view));
		glUniformMatrix4fv(glGetUniformLocation(skyboxShader.Program, "projection"), 1, GL_FALSE, glm::value_ptr(projection));

		glBindVertexArray(skyboxVAO);
		glActiveTexture(GL_TEXTURE1);
		glBindTexture(GL_TEXTURE_CUBE_MAP, cubemapTexture);
		glDrawArrays(GL_TRIANGLES, 0, 36);
		glBindVertexArray(0);
		glDepthFunc(GL_LESS);

		// Swap the screen buffers
		glfwSwapBuffers(window);
	}

	glDeleteVertexArrays(1, &VAO);
	glDeleteBuffers(1, &VBO);
	glDeleteBuffers(1, &EBO);
	glDeleteVertexArrays(1, &skyboxVAO);
	glDeleteBuffers(1, &skyboxVAO);
	delete g_SteveAnim;
	delete g_SteveAnimator;
	glfwTerminate();
	return 0;
}


void DoMovement()
{
	// Camera controls
	if (keys[GLFW_KEY_W] || keys[GLFW_KEY_UP]) camera.ProcessKeyboard(FORWARD, deltaTime);
	if (keys[GLFW_KEY_S] || keys[GLFW_KEY_DOWN]) camera.ProcessKeyboard(BACKWARD, deltaTime);
	if (keys[GLFW_KEY_A] || keys[GLFW_KEY_LEFT]) camera.ProcessKeyboard(LEFT, deltaTime);
	if (keys[GLFW_KEY_D] || keys[GLFW_KEY_RIGHT]) camera.ProcessKeyboard(RIGHT, deltaTime);

	// Evitar que la cámara atraviese el piso
	
	glm::vec3 camPos = camera.GetPosition();

	if (camPos.y < 0.5f)
	{
		camPos.y = 0.5f;
		camera.SetPosition(camPos);
	}

}

// Is called whenever a key is pressed/released via GLFW
void KeyCallback(GLFWwindow* window, int key, int scancode, int action, int mode)
{
	if (key == GLFW_KEY_T && action == GLFW_PRESS)
	{
		stevePosZ = 0.0f;
		steveEstado = 0;
		steveDir = 1.0f;

		g_SteveAnimator->PlayAnimation(g_SteveAnim);
		playFBX = true;

		printf("Animaci�n de Steve iniciada\n");

	}
	if (key == GLFW_KEY_Z && action == GLFW_PRESS)
	{
		foxWalk = true;
		foxJump = false;
		foxAnimTime = 0.0f;
		foxPos = foxPointA;
		foxEstado = 0;
		foxRotation = 0.0f;

		printf("Zorro caminando\n");
	}

	/*if (key == GLFW_KEY_Z && action == GLFW_RELEASE)
	{
		foxWalk = false;
		printf("Zorro detenido\n");
	}*/
	if (key == GLFW_KEY_X && action == GLFW_PRESS)
	{
		foxJump = true;
		//foxWalk = false;
		foxJumpTime = 0.0f;
		printf("Zorro saltando\n");
	}
	if (GLFW_KEY_ESCAPE == key && GLFW_PRESS == action)
	{
		glfwSetWindowShouldClose(window, GL_TRUE);
	}
	if (key >= 0 && key < 1024)
	{
		if (action == GLFW_PRESS)
			keys[key] = true;
		else if (action == GLFW_RELEASE)
			keys[key] = false;
	}
	//Animacion Controlada
	if (key == GLFW_KEY_C && action == GLFW_PRESS)
	{
		chestPlaying = false;
	}

	if (key == GLFW_KEY_V && action == GLFW_PRESS)
	{
		chestPlaying = true;
	}
	//Luces
	if (key == GLFW_KEY_R && action == GLFW_PRESS)
	{
		redSpotOn = !redSpotOn;
		printf("Luz roja: %s\n", redSpotOn ? "ON" : "OFF");
	}

	if (key == GLFW_KEY_B && action == GLFW_PRESS)
	{
		blueSpotOn = !blueSpotOn;
		printf("Luz azul: %s\n", blueSpotOn ? "ON" : "OFF");
	}
}

// Function to handle keyframe animation logic
void AnimationKeys() {
	
}

// Is called whenever the mouse moves
void MouseCallback(GLFWwindow* window, double xPos, double yPos)
{
	if (firstMouse)
	{
		lastX = xPos;
		lastY = yPos;
		firstMouse = false;
	}

	GLfloat xOffset = xPos - lastX;
	GLfloat yOffset = lastY - yPos;  // Reversed since y-coordinates go from bottom to left

	lastX = xPos;
	lastY = yPos;

	camera.ProcessMouseMovement(xOffset, yOffset);
}


void interpolation(void)
{

	KeyFrame[playIndex].incX = (KeyFrame[playIndex + 1].gatoPosX - KeyFrame[playIndex].gatoPosX) / i_max_steps;
	KeyFrame[playIndex].incY = (KeyFrame[playIndex + 1].gatoPosY - KeyFrame[playIndex].gatoPosY) / i_max_steps;
	KeyFrame[playIndex].incZ = (KeyFrame[playIndex + 1].gatoPosZ - KeyFrame[playIndex].gatoPosZ) / i_max_steps;
	KeyFrame[playIndex].headIncGato = (KeyFrame[playIndex + 1].headGato - KeyFrame[playIndex].headGato) / i_max_steps;
	KeyFrame[playIndex].FLegsIncGato = (KeyFrame[playIndex + 1].FLegsGato - KeyFrame[playIndex].FLegsGato) / i_max_steps;
	KeyFrame[playIndex].BLegsIncGato = (KeyFrame[playIndex + 1].BLegsGato - KeyFrame[playIndex].BLegsGato) / i_max_steps;
	KeyFrame[playIndex].tailIncGato = (KeyFrame[playIndex + 1].tailGato - KeyFrame[playIndex].tailGato) / i_max_steps;

	KeyFrame[playIndex].rotGatoInc = (KeyFrame[playIndex + 1].rotGato - KeyFrame[playIndex].rotGato) / i_max_steps;
	KeyFrame[playIndex].inclinacionIncGato = (KeyFrame[playIndex + 1].inclinacionGato - KeyFrame[playIndex].inclinacionGato) / i_max_steps;
}