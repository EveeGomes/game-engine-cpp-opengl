#include <GL/glew.h>
#include <glfw/glfw3.h>
#include <vector>
#include <iostream>
#include <string>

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

   // Set a position for the window on the screen
   glfwSetWindowPos(window, 600, 500);

   /**
   * OpenGL functions live in the GPU, and we need to create a context to use them. A context is an environment that allows us to 
   *  access OpenGL functions and resources! With that context activated, C++ code will be able to know those functions memory addresses 
   *  by fetching them with GLEW, a library that helps us to manage OpenGL extensions and function pointers.
   */
   // To use this context, we must specify the window that we want to use.
   glfwMakeContextCurrent(window);

   // To be able to use OpenGL functions, we need to initialize GLEW! Then, our window will be ready to be rendered.
   if (glewInit() != GLEW_OK)
   {
      std::cout << "Error trying to initialize GLEW." << std::endl;
      return -1;
   }

   /**
   * Source code for the vertex shader
   * 1st, tell the GLSL version to use, in this case, we are using version 330 core profile.
   * 2nd, define the input layout of the vertex shader (vertex input at location zero). There are three floats in the input layout,
   *  which represent the x, y, and z coordinates of the vertex position (ie, it s a 3D vector for each vertex position!).
   * 3rd, the main function, since it's a program and it needs an entry point. Like in C++ it's also called "main".
   *  - on the 1st line a 3D position is converted to a 4D clip space vector (4th component is the 'w coordinate', set to default 1).
   * L9.
   * Besides position, we can also pass other attributes to the vertex shader, such as color, texture coordinates, normals, etc.
   * So, we'll add another input layout for the color attribute, which is a vec3 (3 floats) representing the RGB color of the vertex.
   *  In location 1, meaning at index 1 of the vertex attributes, we have the color attribute. This will allow us to pass color
   *  information to the vertex shader for each vertex. We then declare an output variable for the color, which will be passed to the
   *  fragment shader. The output variable is a vec3, representing the RGB color of the vertex.
   */
   std::string vertexShaderSource = R"(
      #version 330 core
      layout (location = 0) in vec3 position;
      layout (location = 1) in vec3 color;

      out vec3 vColor;

      void main()
      {
         vColor = color;
         gl_Position = vec4(position.x, position.y, position.z, 1.0);
      }
   )";

   /**
   * Next step is to compile the vertex shader source code into a shader object.
   * To do this, we need to --create a shader object-- (create the vertex shader in the graphics card) using the glCreateShader function,
   *  passing in the shader type (GL_VERTEX_SHADER).
   * After creating the shader object (a vertex shader), we need to --attach the source code-- using the glShaderSource function, but first
   *  we need a pointer to the source code string, as a C string. By calling glShaderSource, we pass the shader object we want to work
   *  with, the number of source code strings, and a pointer to the source code string.
   * Then, we need to --compile the shader-- (as the code is already in the graphics card) using the glCompileShader function, passing in 
   *  the shader object we want to compile.
   */
   GLuint vertexShader = glCreateShader(GL_VERTEX_SHADER);
   const char* vertexShaderCStr = vertexShaderSource.c_str();
   glShaderSource(vertexShader, 1, &vertexShaderCStr, nullptr);
   glCompileShader(vertexShader);

   /**
   * Now, we need to --check if the shader compiled successfully--, and if not, we need inform the user about the actual error.
   * So we get the status of the vertex shader compilation using the glGetShaderiv function (iv = integer value).
   * If not successful, we get the error message using the glGetShaderInfoLog function, and print it to the console.
   *  We use a buffer to store that message, and we need to specify the buffer size!
   */
   GLint success;
   glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success);
   if (!success) 
   {
      char infoLog[512];
      glGetShaderInfoLog(vertexShader, 512, nullptr, infoLog);
      std::cerr << "ERROR: VERTEX_SHADER_COMPILATIO_FAILED: " << infoLog << std::endl;
   }

   /**
   * A uniform variable is a global variable in the shader that can be set from the CPU (C++ code) to the GPU, and used in the shader. It
   *  is called "uniform" because its value is constant for all vertices or fragments processed by the shader during a single draw call.
   *  We can use it here to tint the whole shape.
   * We declare it in the fragment shader, and we can set its value from the C++ code. We need to get its location first using
   *  glGetUniformLocation, and then we can set its value using glUniform4f (for a vec4).
   */

   /**
   * Now we write the fragmens shader source code, which is --responsible for calculating the color of each pixel in the triangle--.
   * Similar to the vertex shader, we need to specify the GLSL version; then the output value for this shader, which is a vec4
   *  variable that represents the color of the pixel (the 4th component is the alpha channel, which is set to default 1). IE each
   *  pixel will be written into that variable and passed to the output.
   * Also similar to the vertex shader source code we need an entry point, the main function.
   */
   std::string fragmentShaderSource = R"(
      #version 330 core
      out vec4 FragColor;

      in vec3 vColor;
      uniform vec4 uColor;

      void main()
      {
         FragColor = vec4(vColor, 1.0f) * uColor;
      }
   )";

   /**
   * Then, like we did for vertex shader, we need to create a shader object for the fragment shader, attach the source code, and 
   *  compile it.
   */
   GLuint fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
   const char* fragmentShaderSourceCStr = fragmentShaderSource.c_str();
   glShaderSource(fragmentShader, 1, &fragmentShaderSourceCStr, nullptr);
   glCompileShader(fragmentShader);

   /**
   * And finally, check for any errors during the compilation of the fragment shader, and print it to the console if any.
   */
   glGetShaderiv(fragmentShader, GL_COMPILE_STATUS, &success);
   if (!success) 
   {
      char infoLog[512];
      glGetShaderInfoLog(fragmentShader, 512, nullptr, infoLog);
      std::cerr << "ERROR:FRAGMENT_SHADER_COMPILATION_FAILED: " << infoLog << std::endl;
   }

   /**
   * Combine the vertex and fragment shaders into a shader program, which is used to render the triangle.
   * We create a shader program object (in the graphics card), then attach the vertex and fragment shaders to it.
   * Finally, we can link all the compiled shaders into the whole shader program or graphics pipeline!
   */
   GLuint shaderProgram = glCreateProgram();
   glAttachShader(shaderProgram, vertexShader);
   glAttachShader(shaderProgram, fragmentShader);
   glLinkProgram(shaderProgram);

   /**
   * As always, check for any errors during the linking of the shader program, and print it to the console if any.
   */
   glGetProgramiv(shaderProgram, GL_LINK_STATUS, &success);
   if (!success)
   {
      char infoLog[512];
      glGetProgramInfoLog(shaderProgram, 512, nullptr, infoLog);
      std::cerr << "ERROR:SHADER_PROGRAM_LINKING_FAILED: " << infoLog << std::endl;
   }

   /**
   * Once we confirm the compilation gone well, we can delete the shader objects from the GPU memory, as they are no longer needed 
   *  after linking. This is a good practice to free up resources and avoid memory leaks. The shader program will still work even after
   *  deleting the individual shaders, as the program has already been linked and compiled into a single executable unit.
   */
   glDeleteShader(vertexShader);
   glDeleteShader(fragmentShader);

   // Create a data structure to represent our triangle. Ie, we'll use vectors to store the vertices of the triamgle.
   /** 
   * As color was added to the shader program, we also need to add the data here on the vertices array.
   * L9. To render a rectangle, we need to define four vertices (one for each corner of the rectangle). Each vertex will have a position
   *  and a color attribute. The position is defined by three floats (x, y, z), and the color is defined by three floats (r, g, b). The
   *  vertices are defined in counter-clockwise order, starting from the top-right vertex.
   *  OpenGL renders everything as triangles, so for a rectangle, we need to define two triangles. The first triangle is defined by the
   *  top-right, top-left, and bottom-left vertices. The second triangle is defined by the top-right, bottom-left, and bottom-right
   *  vertices.
   *  However, instead of repeating the same vertices for the second triangle, we can use an index buffer to specify the order of the
   *  vertices. This reduces memory usage as we don't need to send the same data to the GPU multiple times, allowing better GPU
   *  optimization (vertex cache reuse).
   * OpenGL requires that the vertices be defined in counter-clockwise order, which is the default winding order for front-facing
   *  triangles. This means that when we define the vertices of the triangle, we need to specify them in a counter-clockwise order.
   *  If we define them in a clockwise order, OpenGL will consider the triangle to be back-facing and will not render it.
   */
   std::vector<float> vertices =
   {
      0.5f, 0.5f, 0.0f, 1.0f, 0.0f, 0.0f,          // Top-right vertex; red         0
      -0.5f, 0.5f, 0.0f, 0.0f, 1.0f, 0.0f,         // Top-left vertex; green        1
      -0.5f, -0.5f, 0.0f, 0.0f, 0.0f, 1.0f,        // Bottom-left vertex; blue      2
      0.5f, -0.5f, 0.0f, 1.0f, 1.0f, 0.0f          // Bottom-right vertex; yellow   3
   };

   /**
   * An Element Buffer Object (EBO) is a buffer that stores the indices of the vertices that make up the triangles. This allows us to reuse
   *  It's similar to a VBO, but instead of storing vertex data (like attributes: position, color etc), it stores the indices of the
   *  vertices that make up the triangles. This allows us to reuse vertices and reduce memory usage. It tells OpenGL which vertices to use
   *  and which order.
   * Then, we generate a buffer object for the EBO, bind it to the GL_ELEMENT_ARRAY_BUFFER target, and upload the index data to the GPU
   *  using glBufferData. And then we can activate it within the VAO, so that OpenGL knows which EBO to use when drawing the triangles.
   */

   std::vector<unsigned int> indices =
   {
      0, 1, 2, // First triangle
      0, 2, 3  // Second triangle
   };

   /**
   * Now we need to create a Vertex Buffer Object (VBO) to store the vertex data of the triangle.
   * Then, we make it active by binding it, using GL_ARRAY_BUFFER target which indicates this buffer will store an array of vertex
   *  data.
   * Once the buffer is active, we can transfer the vertex data from the CPU (system memory) to the GPU memory using glBufferData
   *  function. The GL_STAIC_DRAW usage indicates that the data will not change frequently, which allows the GPU to optimize the data
   *  storage and access.
   * After sending the data to the GPU, we can unbind the buffer by binding it to 0, which is a good practice to avoid accidental 
   *  modifications to the buffer.
   */
   GLuint vbo;
   glGenBuffers(1, &vbo);
   glBindBuffer(GL_ARRAY_BUFFER, vbo);
   glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(), GL_STATIC_DRAW);
   glBindBuffer(GL_ARRAY_BUFFER, 0);

   GLuint ebo;
   glGenBuffers(1, &ebo);
   glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);
   glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int), indices.data(), GL_STATIC_DRAW);
   // Once the data has been uploaded to the GPU, we can unbind the buffer.
   glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);

   /**
   * With the data in the GPU, we need to tell the graphics pipeline, or more precisely the shader program, how to interpret the data. We
   *  need to specify the layout of the vertex data, which is done using glVertexAttribPointer.
   * OpenGL has a concept called Vertex Array Object (VAO), which is a container that stores the state of the vertex attributes (how the
   *  vertex attributes are laid out in the buffer, and how they map to shader inputs).
   * After creating the VAO, we make it active by binding it. 
   * Then, we tell OpenGL that within the currently bound VAO, we want to associate a buffer we've uploaded data into (the vbo 
   *  previously created), at the source of vertex data.
   * Next step is to tell OpenGL how to interpret the vertex data in the buffer. We specify the layout of the vertex data using
   *  glVertexAttribPointer:
   *   - the 1st parameter is the index of the vertex attribute (location = 0 in the vertex shader).
   *   - the 2nd parameter is the number of components per vertex attribute (3 for x, y, z).
   *   - the 3rd parameter is the data type of each component (GL_FLOAT for float).
   *   - the 4th parameter is whether the data should be normalized (GL_FALSE for no normalization).
   *   - the 5th parameter is the stride, which is the byte offset between consecutive vertex attributes (3 * sizeof(float) for tightly
   *     packed data).
   *   - the 6th parameter is the offset of the first component of the first vertex attribute in the buffer (0 for tightly packed data).
   *     It tells OpenGL where to start reading the vertex data in the buffer. Since we're only using one attribute (position), the offset
   *     is 0 (null).
   * Finally, we enable the vertex attribute array for the specified index (location = 0) using glEnableVertexAttribArray.
   * With those steps, the shader knows how to access the vertex data. So, we can unbind the buffer as well as the VAO. The next thing is
   *  to move on with the drawing process, which will be done in the main loop of the program.
   * 
   * L9.
   * After adding color attribute to the vertex shader, we need to update the vertex attribute pointer to include the color data, in order
   *  for the program to understand how to access the color data for each vertex. The color attribute is located at index 1 in the vertex
   *  shader, and it has 3 components (RGB). The stride is now 6 * sizeof(float) because we have 3 positions and 3 colors for each
   *  vertex. The offset for the color attribute is 3 * sizeof(float), which is the size of the position data.
   *  The offset will be 3*float because the color comes right after the position data which is 3 floats.
   * 
   * Stride: x,y,z,r,g,b
   */
   GLuint vao;
   glGenVertexArrays(1, &vao);
   glBindVertexArray(vao);
   glBindBuffer(GL_ARRAY_BUFFER, vbo);
   glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);

   // Position
   glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
   glEnableVertexAttribArray(0);

   // Color
   glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
   glEnableVertexAttribArray(1);

   glBindBuffer(GL_ARRAY_BUFFER, 0);
   glBindVertexArray(0);

   GLint uColorLoc = glGetUniformLocation(shaderProgram, "uColor");
   
   // If the window was created successfully, we enter the main event loop (which continues until the window is closed).
   while (!glfwWindowShouldClose(window))
   {
      // Draw background color
      glClearColor(0.1f, 0.1f, 0.15f, 1.0f);
      glClear(GL_COLOR_BUFFER_BIT);

      /**
      * Activate the shader program with glUseProgram function which sets the current shader program to be used for rendering.
      * Next, bind the VAO containing the vertex data layout.
      * To finally draw the triangle, we call glDrawArrays function, which takes the primitive type (GL_TRIANGLES), the starting
      *  index (0), and the number of vertices to draw (3).
      */
      glUseProgram(shaderProgram);
      glUniform4f(uColorLoc, 0.0f, 1.0f, 0.0f, 1.0f);
      glBindVertexArray(vao);
      glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

      // Swap the front and back buffers
      glfwSwapBuffers(window);

      // Poll for and to process events
      glfwPollEvents();
   }
    
   // Clean and terminate the GLFW library
   glfwTerminate();

   return 0;
}