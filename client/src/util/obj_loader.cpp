#include "obj_loader.h"

void load_mesh_obj_data(const char* path, std::vector<glm::vec3>& vertices, std::vector<glm::vec2>& texcoords, std::vector<Face>& faces) {
    FILE* obj_file = fopen(path, "r");
    if (!obj_file) {
        std::cerr << "Error loading OBJ file: " << path << std::endl;
        return;
    }

    char current_line[128];
    char* result;

    while (result = fgets(current_line, 128, obj_file)) {
        if (strncmp(current_line, "v ", 2) == 0) {
            float x;
            float y;
            float z;
            if (sscanf(current_line, "v %f %f %f", &x, &y, &z) != 3) {
                std::cerr << "Error loading OBJ file: " << path << std::endl;
                return;
            }
            glm::vec3 vertex = {x,y,z};
            vertices.push_back(vertex);
        } else if (strncmp(current_line, "vt ", 3) == 0) {
            glm::vec2 tex2;
            if (sscanf(current_line, "vt %f %f", &tex2.x, &tex2.y) != 2) {
                std::cerr << "Error loading OBJ file: " << path << std::endl;
                return;
            }
            texcoords.push_back(tex2);
        } else if (strncmp(current_line, "f ", 2) == 0) {
            int vertex_indices[4] = {0,0,0,0};
            int texture_indices[4] = {0,0,0,0};
            int normal_indices[4] = {0,0,0,0};

            char str1[64] = "";
            char str2[64] = "";
            char str3[64] = "";
            char str4[64] = "";

            if (sscanf(current_line, "f %s %s %s %s", str1, str2, str3, str4) < 3) {
                std::cerr << "Error loading OBJ file: " << path << std::endl;
                return;
            };

            if (sscanf(str1, "%d/%d/%d", &vertex_indices[0], &texture_indices[0], &normal_indices[0]) < 1) {
                std::cerr << "Error loading OBJ file: " << path << std::endl;
                return;
            };
            if (sscanf(str2, "%d/%d/%d", &vertex_indices[1], &texture_indices[1], &normal_indices[1]) < 1) {
                std::cerr << "Error loading OBJ file: " << path << std::endl;
                return;
            };
            if (sscanf(str3, "%d/%d/%d", &vertex_indices[2], &texture_indices[2], &normal_indices[2]) < 1) {
                std::cerr << "Error loading OBJ file: " << path << std::endl;
                return;
            };

            Face face = {
                {vertex_indices[0]-1,vertex_indices[1]-1,vertex_indices[2]-1},
                {texture_indices[0]-1,texture_indices[1]-1,texture_indices[2]-1}
            };
            faces.push_back(face);

            if (strlen(str4) != 0) {
                if (sscanf(str4, "%d/%d/%d", &vertex_indices[3], &texture_indices[3], &normal_indices[3]) < 1) {
                    std::cerr << "Error loading OBJ file: " << path << std::endl;
                    return;
                };

                Face face = {
                    {vertex_indices[0]-1,vertex_indices[2]-1,vertex_indices[3]-1},
                    {texture_indices[0]-1,texture_indices[2]-1,texture_indices[3]-1}
                };
                faces.push_back(face);
            }
        }
    }

    fclose(obj_file);
}