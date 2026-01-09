#pragma once
#include "Filee.h"
#include "Bt.h"
using namespace System;
using namespace System::IO;
using namespace System::Drawing;
using namespace System::Windows::Forms;

typedef unsigned long long LL;

namespace Crypt {
	public ref class CryptR
	{
		private:
			template <class T>
			void bin(T a, bool* arr, int n)
			{
				for (int i = n - 1; i >= 0; i--)
				{
					arr[i] = a % 2;
					a /= 2;
				}
			}

			int encrypt_data(Bitmap^ bmp, LL n, array<unsigned char>^ file, LL size, int bits, int step, ProgressBar^ progress);
			array<unsigned char>^ descrypt_data(Bitmap^ bmp, LL n, LL size, int bits, int step, ProgressBar^ progress);
			
			delegate void ProgressCallBack(int max);
			static void set_max(int max)
			{
				process->Maximum = max;
				process->Value = 0;
			}
			static void add_max(int max)
			{
				process->Maximum++;
			}
			static void add(int max)
			{
				process->Value++;
			}
			
			LL size;
			String^ name;
			int s;

			Byte* pixels; bool p;
			bool* bit; bool b;
			array<unsigned char>^ ret_file; bool rf;

	private:
		Bitmap^ bitmap;
		LL nn;
		Filee::FileN^ file;
		int step_;
		String^ key;
		static ProgressBar^ process;
		

	public:
		void set_enc(Bitmap^ bmp, LL n, Filee::FileN^ f, int step);
		void set_dec(Bitmap^ bmp, LL n, Filee::FileN^ f, String^ keyfn);
		bool isyouenrc;
		CryptR() 
		{ 
			isyouenrc = 0; 
			p = 0;
			b = 0;
			rf = 0;
		}
		int  encrypt(Bitmap^ bmp, LL n, Filee::FileN^ f, int step, ProgressBar^ progress);
		int descrypt(Bitmap^ bmp, LL n, Filee::FileN^ f, String^ keyfn, ProgressBar^ progress);

		/*int  encrypt(Bitmap^ bmp, LL n, Filee::FileN^ f, int step);
		int descrypt(Bitmap^ bmp, LL n, Filee::FileN^ f, String^ keyfn);*/

		LL get_size() { return size; }
		String^ get_name() { return name; }
		int get_step() { return s; }
		bool get_enrc() { return isyouenrc; }

		void clear();
		void crash_clear();
	};
}
