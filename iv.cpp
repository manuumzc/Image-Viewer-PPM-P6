#include <SDL.h>
#include <iostream>
#include <fstream> // Para poder abrir los archivos ppm

using namespace std;

string uso(){
	return "Uso: <ejecutable> <imagen.ppm>\n";
}

int main(int argc, char* argv[]){
   	
	if (argc != 2){
		cerr << "Número inválido de argumentos." << endl;
		cerr << uso();
		exit(1);
	}

	ifstream fi(argv[1], ios::binary);
	if (!fi){
		cerr << "No se pudo abrir la imagen: " << argv[1] << endl;
		cerr << uso();
		exit(1);
	}

    string trash;
    getline(fi, trash); // P6
    #ifdef NORMALP6
    getline(fi, trash); // Comentario
    #endif

    int width, height;

    fi >> width;
    fi >> height;

    fi >> trash; // 255, pero se queda el \n
    fi.get(); // Para obtener el \n y que cambie el orden de rgb

    cout << width << " " << height << endl;

    // Crear ventana
    SDL_Window * pwindow = SDL_CreateWindow(
        "Image Viewer", 
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 
        width, height, 
        0
    );
    
    // Obtengo la superficie de la ventana
    SDL_Surface * psurface = SDL_GetWindowSurface(pwindow);

    SDL_Rect rect = {0, 0, 1 , 1}; // x y w h

    Uint8 r, g, b;
    r = 0x0;
    g = 0x0;
    b = 0x0;

    char c;

    for (int i = 0; i < height; i++){
        for (int j = 0; j < width; j++){

            fi.get(c); r = static_cast<Uint8>(c);
            fi.get(c); g = static_cast<Uint8>(c);
            fi.get(c); b = static_cast<Uint8>(c);

            rect.x = j;
            rect.y = i;
            SDL_FillRect(psurface, &rect, SDL_MapRGB(psurface->format, r, g, b));
        }
    }

    //SDL_FillRect(psurface, &rect, SDL_MapRGB(psurface->format, r, g, b));

    bool quit = false;
    SDL_Event e;

    // Bucle principal
    while (!quit) {
        // Handle events
        while (SDL_PollEvent(&e) != 0) {
            if (e.type == SDL_QUIT) {
                quit = true;
            }
        }

      	// Loop principal
        SDL_UpdateWindowSurface(pwindow);
        //cout << "Está en el bucle principal" << endl;
	}

      	

    SDL_DestroyWindow(pwindow);
    SDL_Quit();

    return 0;
}
