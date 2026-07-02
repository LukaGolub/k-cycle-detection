#include <iostream>
#include <fstream>
#include <vector>

using namespace std;

bool ciklusProvjera(int n, int k, const vector<vector<int>> &graf, vector<int> &ciklus, vector<bool> &posjeceni, int trenutni_vrh)
{
   // Izlaz iz rekurzije
   if (ciklus.size() == k)
   {
      if (graf[ciklus.back()][ciklus[0]] == 1)
      {
         return true;
      }
      return false;
   }

   for (int i = 0; i < n; ++i)
   {
      if (graf[trenutni_vrh][i] == 1 && !posjeceni[i])
      {
         ciklus.push_back(i);
         posjeceni[i] = true;

         if (ciklusProvjera(n, k, graf, ciklus, posjeceni, i))
         {
            return true;
         }

         posjeceni[i] = false;
         ciklus.pop_back();
      }
   }

   return false;
}

int main()
{
   string ime_datoteke;
   cout << "Unesite ime datoteke: ";
   cin >> ime_datoteke;

   ifstream file(ime_datoteke);
   if (!file.is_open())
   {
      cout << "Datoteka  ne postoji" << endl;
      return 1;
   }

   int n, k;
   file >> n >> k; // Citanje vrhova i ciklusa

   vector<vector<int>> graf(n, vector<int>(n));

   for (int i = 0; i < n; ++i) // Citanje matrice
   {
      for (int j = 0; j < n; ++j)
      {
         char ch;
         file >> ch;
         graf[i][j] = ch - '0';
      }
   }

   vector<int> ciklus;
   vector<bool> posjeceni(n, false);

   bool postoji = false;
   for (int i = 0; i < n; ++i)
   {
      ciklus.clear();
      posjeceni.assign(n, false);

      ciklus.push_back(i);
      posjeceni[i] = true;

      if (ciklusProvjera(n, k, graf, ciklus, posjeceni, i))
      {
         postoji = true;
         break;
      }
   }

   // Ispis
   if (postoji)
   {
      cout << "Rjesenje: 1" << endl;
   }
   else
   {
      cout << "Rjesenje: 0" << endl;
   }

   return 0;
}
