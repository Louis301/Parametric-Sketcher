

#include "segmentation.h"

#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>


bool LoadAndVerifyDAE(const std::string& filepath, std::vector<Segment>& out_segments) {
    Assimp::Importer importer;
    
    // Флаги постобработки:
    // aiProcess_Triangulate - критически важен, превращает полигоны SketchUp в треугольники.
    // aiProcess_JoinIdenticalVertices - оптимизирует дубликаты вершин.
    // aiProcess_GenSmoothNormals - генерирует нормали, если их нет.
    const aiScene* scene = importer.ReadFile(filepath, 
        aiProcess_Triangulate | 
        aiProcess_JoinIdenticalVertices | 
        aiProcess_GenSmoothNormals);

    // 1. ПРОВЕРКА КОРРЕКТНОСТИ
    if (!scene || scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE || !scene->mRootNode) {
        std::cerr << "Ошибка загрузки Assimp: " << importer.GetErrorString() << std::endl;
        return false; // Загрузка провалилась, scene == nullptr или поврежден
    }

    if (scene->mNumMeshes == 0) {
        std::cerr << "Предупреждение: файл загружен, но не содержит мешей (пустая сцена)." << std::endl;
        return false;
    }

    // 2. ИЗВЛЕЧЕНИЕ СЕГМЕНТОВ ПО МАТЕРИАЛАМ (ЦВЕТАМ)
    for (unsigned int i = 0; i < scene->mNumMeshes; ++i) {
        const aiMesh* mesh = scene->mMeshes[i];
        Segment seg;
        
        // Получаем индекс материала этого конкретного меша
        unsigned int matIndex = mesh->mMaterialIndex;
        seg.name = "Default_Material";
        
        // Извлекаем имя материала из сцены (в SketchUp это имя цвета/текстуры)
        if (matIndex < scene->mNumMaterials) {
            const aiMaterial* material = scene->mMaterials[matIndex];
            aiString matName;
            if (material->Get(AI_MATKEY_NAME, matName) == AI_SUCCESS) {
                seg.name = matName.C_Str();
            }
        }

        // Копируем вершины (Assimp хранит их как массив aiVector3D)
        for (unsigned int v = 0; v < mesh->mNumVertices; ++v) {
            seg.vertices.push_back(mesh->mVertices[v].x);
            seg.vertices.push_back(mesh->mVertices[v].y);
            seg.vertices.push_back(mesh->mVertices[v].z);
        }

        // Копируем индексы (грани)
        for (unsigned int f = 0; f < mesh->mNumFaces; ++f) {
            const aiFace& face = mesh->mFaces[f];
            // Гарантировано 3 индекса на грань из-за флага aiProcess_Triangulate
            for (unsigned int j = 0; j < face.mNumIndices; ++j) {
                seg.indices.push_back(face.mIndices[j]);
            }
        }

        out_segments.push_back(std::move(seg));
    }

    // 3. Успешная загрузка. Память scene освободится автоматически 
    // при уничтожении объекта importer (деструктор ~Importer).
    return true;
}