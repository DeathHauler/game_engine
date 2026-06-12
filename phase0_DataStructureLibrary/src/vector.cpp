//
// Created by bhava on 6/12/2026.
//

//
#include <iostream>
template<typename T> class vector
{
  T  *arr=nullptr;
  int size=0;
  int capacity=2;
  void resize(const int init_size)
  {
    int temp=capacity;
    while (temp<init_size)
      temp*=2;
    capacity=temp;
    if (size>0)
    {
      T* arr2 = new T[capacity];
      for (int i=0;i<size;i++)
      {
        arr2[i]=arr[i];
      }
      delete[] arr;
      arr=arr2;
    }

  }

  public:
  vector(const int init_size,const T& init_value)
  {
    if (capacity<init_size)
      while (capacity<init_size)
      {
        capacity*=2;
      }


    arr = new T[capacity];
    size=init_size;
    for (int i=0;i<size;i++)
    {
      arr[i]=init_value;
    }

  }
  ~vector()
  {
    delete []arr;
  }
  T& operator[] (int index)
  {
    if (index>=size)
    {
      std::cerr<<"Out of bounds!"<<std::endl;
    }

    if (index<0)
      return arr[index+size];

    return arr[index];
  }


};


int main()
{
  vector<int> v(2,3);
  vector<float> vf(2,3.0);
  std::cout<<v[0]<<" "<<v[1]<<std::endl;
  std::cout<<vf[0]<<" "<<vf[1]<<std::endl;

}