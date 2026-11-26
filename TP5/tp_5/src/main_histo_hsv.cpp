#include <sstream>

#define cimg_display 0
#include <CImg.h>

#include <histogramme.hpp>

using Image = cimg_library::CImg<float>;

void histoHsv(Image const& img, int nbClasses) {
	// canal 0 : H (hue, teinte) dans [0, 360]
	// canal 1 : S (saturation) dans [0, 1]
	// canal 2 : V (value, valeur) dans [0, 1]
	Image hsv = img.get_RGBtoHSV();

	Histogramme<std::greater<Classe>> histog(0.0, 255.0, nbClasses);
	Image canal_h = img.get_channel(0);
	Image canal_s = img.get_channel(1);
	Image canal_v = img.get_channel(2);

	for (int i=0 ; i<hsv.width()*hsv.height() ; i++)
	{
		int center = hsv.width()/2;
		int rayon = hsv.height()/3;

		if (canal_s[i] != 0)
			histog.ajouter(canal_h[i]);

		// if (/* Faut raisonner sur l'hypoténuse mais aucune idée de comment faire */)
		{
			canal_h[i] = 0;
			canal_s[i] = 0;
			canal_v[i] = 0;
		}

	}

	// Image 500×500×1 pixels (CImg permet des images 3 dimensions, on met 1 pour la profondeur)
	// avec 3 canaux pour la couleur : H, S, V
	Image out(500, 500, 1, 3);

	out.HSVtoRGB();
	out.save("histogram.bmp");
}

int main(int argc, char** argv) {
	std::string filename = "assets/logo_google.bmp";
	int nbClasses = 12;

	if(argc >= 2) filename = argv[1];
	if(argc >= 3) std::istringstream{argv[2]} >> nbClasses;

	Image img(filename.c_str());

	histoHsv(img, nbClasses);
}
