#pragma once

#include <cstddef>
#include <cstdint>
#include <vector>

/**
 * Convertit une matrice de couleurs 0xRRGGBBAA en tampon plat RGBA.
 * Le tampon est directement utilisable avec write_bmp_from_rgba_matrix().
 */
template <std::size_t NOMBRE_LIGNES, std::size_t NOMBRE_COLONNES>
std::vector<uint8_t>
matriceVersRgba(const unsigned long (&matrice)[NOMBRE_LIGNES][NOMBRE_COLONNES]) {
	std::vector<uint8_t> rgba(NOMBRE_LIGNES * NOMBRE_COLONNES * 4);

	for (std::size_t i = 0; i < NOMBRE_LIGNES; ++i)
		for (std::size_t j = 0; j < NOMBRE_COLONNES; ++j) {
			const uint32_t pixel = static_cast<uint32_t>(matrice[i][j]);
			const std::size_t k = (i * NOMBRE_COLONNES + j) * 4;

			rgba[k + 0] = (pixel >> 24) & 0xFF; // R
			rgba[k + 1] = (pixel >> 16) & 0xFF; // G
			rgba[k + 2] = (pixel >> 8) & 0xFF;  // B
			rgba[k + 3] = pixel & 0xFF;         // A
		}

	return rgba;
}
