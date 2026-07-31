#include <glfw/glfw3.h>
#include <iostream>

int main() {

   // If failed to initialize GLFW, print an error message and return -1
   if (!glfwInit())
   {
      std::cerr << "Failed to initialize GLFW" << std::endl;
      return -1;
   }

   // Attemp to create a window. The function returns a pointer to the window object if successful, or NULL if it fails.
   GLFWwindow* window = glfwCreateWindow(1280, 720, "GameDevelopmentProject", nullptr, nullptr);
   if (window == nullptr)
   {
      std::cout << "Error creating window" << std::endl;
      
      // Clean and terminate the GLFW library
      glfwTerminate();
      return -1;
   }

   // Set a position for the window on the screen
   glfwSetWindowPos(window, 600, 500);

   // If the window was created successfully, we enter the main event loop (which continues until the window is closed).
   while (!glfwWindowShouldClose(window))
   {
      // Poll for and process events
      glfwPollEvents();
   }

   // Clean and terminate the GLFW library
   glfwTerminate();

   return 0;
}