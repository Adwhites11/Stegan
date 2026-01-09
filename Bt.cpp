#include "Bt.h"

typedef unsigned long long LL;

void Bt::bt::writeAs(String^ name)
{
	bmp->Save(name);
}

void Bt::bt::write(String^ name)
{
	File::Delete(name);

	bmp->Save(name);
}

void Bt::bt::set_bmp(Bitmap^ b)
{
	bmp = b;
}


int Bt::bt::open(String^ name, int s)
{
	image_name = name;
	bmp = gcnew Bitmap(image_name);
	if (bmp->GetPixelFormatSize(bmp->PixelFormat) != 24)
	{
		image_name = nullptr;
		delete bmp;
		st.isopenbmp = 0;
		return 1;
	}

	image_size = bmp->Size;

	st.encrypted = 0;
	st.changed = 0;

	st.isopenbmp = 1;

	image_size_text = image_size.Width.ToString() + " x " + image_size.Height.ToString();
	image_volume_text = ((LL)((LL)image_size.Width * (LL)image_size.Height * (LL)3)).ToString() + " байт";
	changemaxfiles(s);

	return 0;
}

bool Bt::bt::show(PictureBox^ pb)
{
	PictureCallback^ pc = gcnew PictureCallback(set_pic);
	picbox = pb;
	if (bmp == nullptr) return 1;
	if (image_size.Width >= pb->Width)
		pb->SizeMode = PictureBoxSizeMode::Zoom;
	else if (image_size.Width < pb->Width)
		pb->SizeMode = PictureBoxSizeMode::CenterImage;

	picbox->Invoke(pc, bmp);
	return 0;
}

void Bt::bt::clear(PictureBox^ pb)
{
	if (st.isopenbmp == 1)
	{
		delete bmp;
	}

	pb->Image = nullptr;
	pb->ResetBackColor();
	pb->Invalidate();

	st.isopenbmp = 0;
	st.encrypted = 0;
	st.changed = 0;

	image_name = nullptr;
	image_size = image_size.Empty;

	image_size_text = nullptr;
	image_volume_text = nullptr;
	max_crypt_size_text = nullptr;
}

void Bt::bt::changemaxfiles(int s)
{
	max_crypt_size_text = "Максимальный размер шифруемого файла: \n" + (((LL)image_size.Width * (LL)image_size.Height * (LL)3) / (LL)8 / (LL)s).ToString() + " байт, "
		+ ((((LL)image_size.Width * (LL)image_size.Height * (LL)3) / (LL)8 / (LL)s) / (LL)1024).ToString() + " кб, "
		+ round1(((((double)image_size.Width * (double)image_size.Height * (double)3) / (double)8.0 / (double)s) / (double)1024.0 / (double)1024.0), 3).ToString() + " мб";
}