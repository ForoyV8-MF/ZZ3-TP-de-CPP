#include <random>
#include <sstream>

#include "comparateur.hpp"
#include "histogramme.hpp"

int main() {
  std::random_device                     rd;
  std::mt19937                           gen(rd());
  std::uniform_real_distribution<double> dis(0.0, 20.0);

  Echantillon rnd_sample1;

  for (int i=0 ; i<9 ; i++)
    rnd_sample1.ajouter(dis(gen));

  Histogramme<> Hist1;
  Hist1.ajouter(rnd_sample1);

  std::stringstream ss;
  // ss << Hist1;
  std::cout << ss.str() << std::endl;

  return 0;
}
