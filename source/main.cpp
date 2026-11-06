#include <GL/glew.h>
#include <glfw/glfw3.h>
#include <vector>
#include <iostream>

int main() {

   // If failed to initialize GLFW, print an error message and return -1
   if (!glfwInit())
   {
      std::cerr << "Failed to initialize GLFW" << std::endl;
      return -1;
   }

   // Tell GLEW which OpenGL context and version to use. In this case, we are using OpenGL version 3.3 and the core profile.
   glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
   glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
   glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

   // Attemp to create a window. The function returns a pointer to the window object if successful, or NULL if it fails.
   GLFWwindow* window = glfwCreateWindow(1280, 720, "GameDevelopmentProject", nullptr, nullptr);
   if (window == nullptr)
   {
      std::cout << "Error creating window" << std::endl;
      
      // Clean and terminate the GLFW library
      glfwTerminate();
      return -1;
   }

   // Create a data structure to represent our triangle. Ie, we'll use vectors to store the vertices of the triamgle.
   std::vector<float> vertices =
   {
      0.0f, 0.5f, 0.0f,    // Top vertex
      -0.5f, -0.5, 0.0f,   // Bottom left vertex
      0.5f, -0.5f, 0.0f    // Bottom right vertex
   };

   // Set a position for the window on the screen
   glfwSetWindowPos(window, 600, 500);

   // To use this context, we must specify the window that we want to use.
   glfwMakeContextCurrent(window);

   // To be able to use OpenGL functions, we need to initialize GLEW! Then, our window will be ready to be rendered.
   if (glewInit() != GLEW_OK)
   {
      std::cout << "Error trying to initialize GLEW." << std::endl;
      return -1;
   }
   
   // If the window was created successfully, we enter the main event loop (which continues until the window is closed).
   while (!glfwWindowShouldClose(window))
   {
      // Draw background color
      glClearColor(1.0f, 0.0f, 0.0f, 1.0f);
      glClear(GL_COLOR_BUFFER_BIT);

      // Swap the front and back buffers
      glfwSwapBuffers(window);

      // Poll for and to process events
      glfwPollEvents();
   }

   // Clean and terminate the GLFW library
   glfwTerminate();

   return 0;
}