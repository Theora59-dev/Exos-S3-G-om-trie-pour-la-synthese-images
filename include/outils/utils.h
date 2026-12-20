#pragma once
#include "outils/vecteur_2d.h"

class Utils {
  public:
	static constexpr double PI = 3.14159265358979323846;
	static constexpr double racine2 = 1.414213562;
	static constexpr double epsilon = 0.01;

	/**
	 * TACHE :
	 * A: un point quelconque du  plan
	 * {P[0], P[1], P[2], ..., P[m]} : un polygone quelconque
	 * DONNEES :
	 *
	 * RESULTATS :
	 * Alpha0 + alpha1 + .... + alpham
	 * Où alphai = angle orienté (AP[i], AP[i+1] pour i = 0...m-1)
	 * HYPOTHÈSES :
	    on supporse m >= 2 (le polygone considérer doit être un triangle )
	 */
	static double angleCapable(const Vecteur2D &A, const Vecteur2D P[], const int m) {
		const int m1 = m + 1;
		double alpha;
		int i;
		Vecteur2D v1, v2;
		for (i = 0, alpha = 0, v1 = P[0] - A; i <= m + 1; ++i, v1 = v2) {
			v2 = P[i % m1] - A;
			double theta = v1.angle_oriente_entre(v2);
			alpha += theta;
		}
		return alpha;
	}

	static void resoudre_systeme_22(const Vecteur2D &A, const Vecteur2D &B, const Vecteur2D &C,
	                                double &x, double &y) {
		double det = A.determinant(B);
		x = C.determinant(B) / det;
		y = A.determinant(C) / det;
	}
	static void inter_droite_droite(const Vecteur2D &P0, const Vecteur2D &P1, const Vecteur2D &Q0,
	                                const Vecteur2D &Q1, double &s, double &t) {
		Vecteur2D P0Q0 = Q0 - P0;
		Vecteur2D P0P1 = P1 - P0;
		Vecteur2D Q1Q0 = Q0 - Q1;
		resoudre_systeme_22(P0P1, Q1Q0, P0Q0, s, t);
	}
	/*
	 * Calcule le pts d'intersection I entre la demi droite définie par [P0, P1]
	 */
	static bool inter_demi_droite_segment(const Vecteur2D &P0, const Vecteur2D &P1,
	                                      const Vecteur2D &Q0, const Vecteur2D &Q1, double &s,
	                                      double &t) {
		inter_droite_droite(P0, P1, Q0, Q1, s, t);
		return 0 <= s && 0 <= t && t <= 1;
	}
};
