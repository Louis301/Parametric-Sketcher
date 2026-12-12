#include "stl_model_view/stl_model.h"

#include "segmentation/segmentation.h"


int EXIT_STATUS = 0;

//----------------------------------------------------------------------------------------------------
int main(int argc, char* argv[]) 
{
//	EXIT_STATUS = stl_review("simple.stl", argc, argv);

  std::string filepath = std::string(ASSETS_DIR) + "/dae/" + "sample1.dae";
	std::vector<Segment> out_segments;

  bool b_ = LoadAndVerifyDAE(filepath, out_segments);

	// std::cout << "out_segments.size() => " << out_segments.size() << std::endl;
	// std::cout << "b_ => " << b_ << std::endl;

	if (b_) {
    // Выводим список сегментов
		int id = 0;
    std::cout << "\n=== Доступные сегменты ===" << std::endl;
    for (const auto& seg : out_segments) {
        std::cout << "[" << id++ << "] " << seg.name 
                  << " (треугольников: " << seg.indices.size() / 3 << ")" << std::endl;
    }
    std::cout << "=========================\n" << std::endl;
	}
	

	return EXIT_STATUS;
}

