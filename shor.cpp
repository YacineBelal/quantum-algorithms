
#include <iostream>
#include <cstdlib>
#include <tuple>
#include <cmath>
#include <vector>

#include "qpp.h"


using namespace std;

int main() {
    using namespace qpp;
    // nombre à factoriser
    bigint N = 15;
    bigint a = rand((bigint)(3),N-1);
    while(gcd(a,N)!= 1)
    {
    a = rand((bigint)3,N-1);    
    }
    
    cout << a << endl;

    // nombre de qubits nécéssaire pour représenter 2 fois le chiffre N 
    // premiers logN qubits pour représenter le chiffre à factoriser
    // et le reste pour les qubits résultats de l'application de la fonction fa(k)=a^k mod N  
    idx n = (idx) (ceil(2* log2(N)));
    idx D = (idx) (pow(2,n));
    cout << " Factorisé N = " << N << " qui est premier avec " << a << endl;
    cout << " n = " << n << " D = 2^n = " << D << endl;

     // les n premières etiquettes 
    vector<idx> first_subsys(n);
    // peupler le vecteur avec des 0
    iota(begin(first_subsys),end(first_subsys), 0);

    
    // les n dernières etiquettes
    vector<idx> second_subsys(n);
    // peupler le vecteur avec des n
    iota(begin(second_subsys), end(second_subsys), n);

    //  préparer l'état du système quantique
    
    ket psi = kron(st.zero(2 * n - 1), 1_ket);

    
    // appliquer la transformée de hadamard sur les n premiers qubits
    for (idx i = 0; i < n; ++i) {
        psi = apply(psi, gt.H, {i});
    }

    // appliquer la fonction d'exponentiation modulaire
    
  
    for (idx i = 0; i < n; ++i) {
        // calculer 2^(n-i-1) mod N
        idx j = (idx)(llround(pow(2, n - i - 1)));
        // calculer a^(2^(n-i-1)) mod N
        idx aj = modpow(a, j, N);
        // appliquer la porte de multiplication controlée
        psi = applyCTRL(psi, gt.MODMUL(aj, N, n), {i}, second_subsys);
    }
  
    // appliquer la transformé de fourrier
    psi = applyTFQ(psi, first_subsys);
    // Fin de l'étape quantique

        
    auto measured1 = measure_seq(psi, first_subsys); // measurer les n premiers qubits
    std::vector<idx> vect_results1 = std::get<RES>(measured1); // resultats
    double prob1 = std::get<PROB>(measured1); // probabilité du result
    idx n1 = multiidx2n(vect_results1, std::vector<idx>(n, 2)); // conversion en entier 
    double x1 = static_cast<double>(n1) / D; // multiple de 1/r

    std::cout << ">> résultat de la mesure:  " << disp(vect_results1, " ") << " ";
    std::cout << "i.e. j = " << n1 << " avec une probabilité de " << prob1;
    std::cout << '\n';

    bool failed = true;
    idx r1 = 0, c1 = 0;
    for (auto&& elem : convergents(x1, 10)) {
        std::tie(c1, r1) = elem;
        double c1r1 = static_cast<double>(c1) / r1;
        if (abs(x1 - c1r1) < 1. / std::pow(2, (n - 1) / 2.)) {
            failed = false;
            break;
        }
    }
    if (failed) {
        std::cout << ">> La factorisation a échouée, réessayez svp !\n";
        std::exit(EXIT_FAILURE);
    }

     
    auto measured2 = measure_seq(psi, first_subsys);
    std::vector<idx> vect_results2 = std::get<RES>(measured2);
    double prob2 = std::get<PROB>(measured2); 
    idx n2 = multiidx2n(vect_results2, std::vector<idx>(n, 2)); 
    double x2 = static_cast<double>(n2) / D; 

    std::cout << ">> Seconde mesure : " << disp(vect_results2, " ") << " ";
    std::cout << "i.e. j = " << n2 << " avec une probablité de : " << prob2;
    std::cout << '\n';

    failed = true;
    idx r2 = 0, c2 = 0;
    for (auto&& elem : convergents(x2, 10)) {
        std::tie(c2, r2) = elem;
        double c2r2 = static_cast<double>(c2) / r2;
        if (abs(x2 - c2r2) < 1. / std::pow(2, (n - 1) / 2.)) {
            failed = false;
            break;
        }
    }
    if (failed) {
        std::cout << " La factorisation a échouée, réessayez svp !!\n";
        std::exit(EXIT_FAILURE);
    }
    

    
    idx r = lcm(r1, r2); 
    std::cout << ">> r = " << r << ", a^r mod N = " << modpow(a, r, N) << '\n';
    if (r % 2 == 0 && modpow(a, r / 2, N) != static_cast<bigint>(N - 1)) {
        std::cout << ">> Facteurs possibles : ";
        std::cout << gcd(modpow(a, r / 2, N) - 1, N) << " ";
        std::cout << gcd(modpow(a, r / 2, N) + 1, N) << '\n';
    } else {
        std::cout << "La factorisation a échouée, réessayez svp !!!\n";
        std::exit(EXIT_FAILURE);
    }
  



}
