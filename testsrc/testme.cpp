#include <iostream>
#include <fstream>
using namespace std;
const char *Filename = "Testme.dat";

static void writedata(void)
{
  double input[400];
  for (int i=0;i<400;i++)
    {
      input[i] = (double) i;
    }
  ofstream myin(Filename, std::ofstream::out);
  myin.write((char *)input, sizeof(input));
  myin.close();
}
static void readdata(const char *file)
{
  const int NVAR = 400;
  double input[NVAR];
  ifstream myin(file, std::ifstream::in);
  cout << "SIZE: " << sizeof(input) << endl;
  memset(input, 0, sizeof(input));
  int N = NVAR;
  myin.read((char *)input, N * sizeof(double));

  myin.close();
  for (int i=0;i<210;i+=2)
    {
      cout << i << " " << input[i] << " " << input[i+1] << endl;
    }
}
int main (int arc, char **argv)
{
  //writedata();
  readdata("results.dat");
  exit(0);
}
