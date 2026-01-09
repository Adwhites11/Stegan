#include "Crypt.h"
#include <cmath>
#include <new>
#include <ctime>

void Crypt::CryptR::set_enc(Bitmap^ bmp, LL n, Filee::FileN^ f, int step)
{
	bitmap = bmp;
	nn = n;
	file = f;
	step_ = step;
}

void Crypt::CryptR::set_dec(Bitmap^ bmp, LL n, Filee::FileN^ f, String^ keyfn)
{
	bitmap = bmp;
	nn = n;
	file = f;
	key = keyfn;
}



int Crypt::CryptR::encrypt_data(Bitmap^ bmp, LL n, array<unsigned char>^ file, LL size, int bits, int step, ProgressBar^ progress)
{
	ProgressCallBack^ setmax = gcnew ProgressCallBack(set_max);
	ProgressCallBack^ addmax = gcnew ProgressCallBack(add_max);
	ProgressCallBack^ add_ = gcnew ProgressCallBack(add);
	// шифрование самого файла
	bit = new bool[bits];
	b = 1;
	Color col;
	int w = 0;
	int h = 0;
	int s = bits * size * step;
	while (s % 3 != 0) s++;


	if (s / 3 > bmp->Size.Width* bmp->Size.Height)
	{
		delete[] bit;
		return 1;
	}
	try
	{
		pixels = new Byte[s];
	}
	catch (std::bad_alloc & ba)
	{
		String^ w;
		const char* wh = ba.what();
		for (int i = 0; wh[i] != '\0'; i++)
			w += Char(wh[i]);
		MessageBox::Show(w + " " + s.ToString());
		return 5;
	}
	if (progress != nullptr)
		progress->Invoke(setmax, 100);
	p = 1;

	int count_s = s / 3 / 46;
	for (int i = 0; i < s / 3; i++)
	{
		col = bmp->GetPixel(w, h);
		pixels[i * 3] = col.R;
		pixels[i * 3 + 1] = col.G;
		pixels[i * 3 + 2] = col.B;
		w++;
		if (w >= bmp->Size.Width)
		{
			w = 0;
			h++;
		}		
			
		if (progress != nullptr)
			if (i % count_s == 0)
				progress->Invoke(add_, 0);
			
	}

	count_s = size / 3;
	for (int i = 0; i < size; i++)
	{
		bin(file[i], bit, bits);
		for (int j = i * bits * step, k = 0; k < bits; j += step, k++)
		{
			if (j == n)
				return 3;
			if (pixels[j] % 2 == bit[k]) continue;
			else if ((pixels[j] % 2) == 1 && bit[k] == 0) pixels[j]--;
			else if ((pixels[j] % 2) == 0 && bit[k] == 1) pixels[j]++;
		}
	
		if (progress != nullptr)
			if (i % count_s == 0)
				progress->Invoke(add_, 0);
			
	}
	w = 0;
	h = 0;
	
	count_s = s / 3 / 51;
	for (int i = 0; i < s / 3; i++)
	{
		bmp->SetPixel(w, h, Color::FromArgb(pixels[i * 3], pixels[i * 3 + 1], pixels[i * 3 + 2]));
		if (progress != nullptr)
		{
			if (progress->Value == progress->Maximum)
				progress->Invoke(addmax, 0);
			if (i % count_s == 0)
				progress->Invoke(add_, 0);
		}
			
		w++;
		if (w >= bmp->Size.Width)
		{
			w = 0;
			h++;
		}
		
	}
	if (progress != nullptr)
		progress->Invoke(setmax, 100);
	delete[] pixels;	p = 0;
	delete[] bit;		b = 0;
	
	
	return 0;
}

int Crypt::CryptR::encrypt(Bitmap^ bmp, LL n, Filee::FileN^ f, int step, ProgressBar^ progress)
{
	process = progress;
	int var = encrypt_data(bmp, n, f->file, f->size, 8, step, process);
	if (var == 5) return 5;
	else if (var == 3) return 3;
	else if (var == 1) return 1;

	size = f->size;
	name = f->name;
	s = step;

	isyouenrc = 1;

	return 0;
}

array<unsigned char>^ Crypt::CryptR::descrypt_data(Bitmap^ bmp, LL n, LL size, int bits, int step, ProgressBar^ progress)
{
	ProgressCallBack^ setmax = gcnew ProgressCallBack(set_max);
	ProgressCallBack^ addmax = gcnew ProgressCallBack(add_max);
	ProgressCallBack^ add_ = gcnew ProgressCallBack(add);
	Color col;
	int w = 0;
	int h = 0;
	int s = bits * size * step;
	while (s % 3 != 0) s++;

	pixels = new Byte[s];
	p = 1;
	if (progress != nullptr)
		progress->Invoke(setmax, 100);
	
	int count_s = s / 3 / 85;
	for (int i = 0; i < s / 3; i++)
	{
		col = bmp->GetPixel(w, h);
		pixels[i * 3] = col.R;
		pixels[i * 3 + 1] = col.G;
		pixels[i * 3 + 2] = col.B;
		w++;
		if (w >= bmp->Size.Width)
		{
			w = 0;
			h++;
		}
		if (progress != nullptr)
			if (i % count_s == 0)
				progress->Invoke(add_, 0);
	}
	int u = 0;
	w = 0;
	Char stop = 0;
	bit = new bool[bits];
	b = 1;
	ret_file = gcnew array<unsigned char>(size);
	rf = 1;
	count_s = size / 15;
	do
	{
		stop = 0;
		for (int j = 0; j < bits; j++, u += step)
			bit[j] = pixels[u] % 2;
		for (int x = 0, k = bits - 1; k >= 0; k--, x++)
			if (bit[x] == 1)
				stop = stop + pow(2, k);
		ret_file[w] = stop;
		w++;
		if (progress != nullptr)
		{
			if (progress->Value == progress->Maximum)
				progress->Invoke(addmax, 0);
			if (w % count_s == 0)
				progress->Invoke(add_, 0);
		}
	} while (w < size);
	if (progress != nullptr)
		progress->Invoke(setmax, 100);
	delete[] bit;		b = 0;
	delete[] pixels;	p = 0;
	rf = 0;
	return ret_file;
}

int Crypt::CryptR::descrypt(Bitmap^ bmp, LL n, Filee::FileN^ f, String^ keyfn, ProgressBar^ progress)
{
	int step;
	f->isopen = 1;
	if (isyouenrc == 1)
	{
		f->size = size;
		f->name = name;
		step = s;
	}
	else
	{
		FileStream^ fs;
		fs = File::Open(keyfn, FileMode::Open);
		BinaryReader frd(fs);
		f->size = frd.ReadInt64();
		f->name = frd.ReadString();
		step = frd.ReadInt32();
		frd.Close();
		fs->Close();
	}
	f->isdescr = 1;
	if (f->size >= n)
	{
		f->close();
		return 1;
	}

	process = progress;
	f->file = descrypt_data(bmp, n, f->size, 8, step, process);
	return 0;
}

void Crypt::CryptR::clear()
{
	size = 0;
	name = nullptr;
	s = 0;

	isyouenrc = 0;

	delete file;
	delete bitmap;
	
}

void Crypt::CryptR::crash_clear()
{
	if (p) delete[] pixels;
	if (b) delete[] bit;
	if (rf)	delete[] ret_file;
}