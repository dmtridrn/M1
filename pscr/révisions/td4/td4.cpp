
#include <vector>
#include <thread>
#include <iostream>
#include <atomic>
#include <mutex>
#include <random>
#include "../../td/td3/mtrand.h"
using namespace std;

class Compte
{
    mutable recursive_mutex m;
    int solde;

public:
    Compte(int solde = 0) : solde(solde) {}

    void crediter(int val)
    {
        lock_guard g(m);
        solde += val;
    }

    bool debiter(int val)
    {
        lock_guard g(m);
        bool doit = solde >= val;
        if (doit)
        {
            solde -= val;
        }
        return doit;
    }

    int getSolde() const
    {
        lock_guard g(m);
        return solde;
    }

    void lock() const
    {
        m.lock();
    }
    void unlock() const
    {
        m.unlock();
    }

    // NB : vector exige Copyable, mais mutex ne l’est pas...
    Compte(const Compte &other)
    {
        lock_guard g(other.m);
        solde = other.solde;
    }
};

class Banque
{
    using comptes_t = std::vector<Compte>;
    comptes_t comptes;
    mutable mutex mb;

public:
    Banque(size_t ncomptes, size_t solde) : comptes(ncomptes, Compte(solde))
    {
    }
    void transfert(size_t deb, size_t cred, unsigned int val)
    {
        Compte &debiteur = comptes[deb];
        Compte &crediteur = comptes[cred];
        if (deb > cred)
        {
            unique_lock g1(crediteur);
            unique_lock g2(debiteur);
            if (debiteur.debiter(val))
            {
                crediteur.crediter(val);
            }
            return;
        }
        unique_lock g1(debiteur);
        unique_lock g2(crediteur);
        if (debiteur.debiter(val))
        {
            crediteur.crediter(val);
        }
    }

    bool comptabiliser(int attendu) const
    {
        int bilan = 0;
        int id = 0;
        for (const auto &compte : comptes)
        {
            compte.lock();
            if (compte.getSolde() < 0)
            {
                cout << "Compte " << id << " en négatif : " << compte.getSolde() << endl;
            }
            bilan += compte.getSolde();
            id++;
        }
        for (const auto &compte : comptes){
            compte.unlock();
        }

        if (bilan != attendu)
        {
            cout << "Bilan comptable faux : attendu " << attendu << " obtenu : " << bilan << endl;
        }
        return bilan == attendu;
    }

    size_t size() const
    {
        return comptes.size();
    }
};
int main()
{
    size_t N = 10;
    size_t K = 10;
    size_t SOLDEINITIAL = 1000;
    Banque b{K, SOLDEINITIAL};
    vector<thread> threads;
    threads.reserve(N);
    // 1
    for (int x = 0; x < N; ++x)
    {
        threads.emplace_back(
            [&b]
            {
                for (int y = 0; y < 10000; ++y)
                {
                    int i = mtrand(0, b.size());
                    int j = mtrand(0, b.size());
                    int m = mtrand(70, 101);
                    b.transfert(i, j, m);
                }
            });
    }
    for (auto &t : threads)
    {
        t.join();
    }
    /*
    2:
    oui, mais transction pas atomique
    5: un thread peut pas lock 2 fois le meme mutex, recursive_mutex maintient un compteur de réentrance
    6: t1 veut faire a->b, t2 veut faire b->a, t1 lock b, t2 lock a, t1 peut plus lock a et t2 peut plus lock b
    7: comptable lis le solde de A, avant qu'il lise le solde de B: A donne 10 à B, il lit B et en tout il a 10 de trop
    */
}