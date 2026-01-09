#pragma once
#include <cmath>
using namespace System;
using namespace System::Drawing;
using namespace System::Windows::Forms;
using namespace System::IO;

namespace Bt {
	public ref class bt
	{
		ref struct state
		{
			bool isopenbmp;
			bool encrypted;
			bool changed;
		};
	private:
		state st;

		Bitmap^ bmp;
		static PictureBox^ picbox;

		String^ image_name;
		Size image_size;

		String^ image_size_text;
		String^ image_volume_text;
		String^ max_crypt_size_text;

		delegate void PictureCallback(Bitmap^ bmp);
		static void set_pic(Bitmap^ bmp)
		{
			picbox->Image = bmp;
		}

		double round1(double arg, short PRECISION)
		{
			double dif = 1.0;
			if (PRECISION < 0) while (PRECISION++) dif /= 10.0;
			else while (PRECISION--) dif *= 10.0;
			return floor(arg * dif + 0.5) / dif;
		}
	public:
		int open(String^ name, int s);
		void writeAs(String^ name);
		void write(String^ name);
		bool show(PictureBox^ pb);
		void clear(PictureBox^ pb);
		void changemaxfiles(int s);

		void set_bmp(Bitmap^ b);

		void set_st_op(bool s) { st.isopenbmp = s; }
		void set_st_en(bool s) { st.encrypted = s; }
		void set_st_ch(bool s) { st.changed = s; }

		bool get_st_op() { return st.isopenbmp; }
		bool get_st_en() { return st.encrypted; }
		bool get_st_ch() { return st.changed; }

		String^ get_im_size() { return image_size_text; }
		String^ get_im_volume() { return image_volume_text; }
		String^ get_max_cr_size() { return max_crypt_size_text; }
		String^ get_name() { return image_name; }
		Size^ get_size() { return image_size; }

		Bitmap^ retbmp() { return bmp; }
	};
}
