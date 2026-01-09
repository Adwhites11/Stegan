#include "opening.h"

System::Drawing::Font^ load_font()
{
	String^ family;
	String^ sizes;
	String^ style;
	String^ unit;
	String^ gdi;
	String^ isv;

	System::Drawing::Font^ font;

	bool isfont;
	try
	{
		FileStream^ fs = File::Open("font", FileMode::Open);
		BinaryReader read(fs);
		int size = fs->Length;
		array<wchar_t>^ file = read.ReadChars(size);
		int i = 0;
		while (file[i] != '\n')
		{
			family += file[i];
			i++;
		}
		i++;
		while (file[i] != '\n')
		{
			sizes += file[i];
			i++;
		}
		i++;
		while (file[i] != '\n')
		{
			style += file[i];
			i++;
		}
		i++;
		while (file[i] != '\n')
		{
			unit += file[i];
			i++;
		}
		i++;
		while (file[i] != '\n')
		{
			gdi += file[i];
			i++;
		}
		i++;
		while (file[i] != '\n')
		{
			isv += file[i];
			i++;
			if (i == file->Length) break;
		}

		delete fs;
		delete file;
		isfont = 1;
	}
	catch (IOException^)
	{

	}
	if (isfont)
	{
		wchar_t* size1 = new wchar_t[sizes->Length];
		for (int i = 0; i < sizes->Length; i++)
			size1[i] = sizes[i];

		wchar_t* style1 = new wchar_t[2];
		style1[0] = style[0];
		style1[1] = '\0';

		wchar_t* unit1 = new wchar_t[2];
		unit1[0] = unit[0];
		unit1[1] = '\0';

		FontFamily^ f = gcnew FontFamily(family);

		float s = _wtof(size1);

		FontStyle st;
		if (style[0] != '-')
		{
			switch (_wtoi(style1))
			{
			case 0: st = System::Drawing::FontStyle::Regular; break;
			case 1: st = System::Drawing::FontStyle::Bold;  break;
			case 2: st = System::Drawing::FontStyle::Italic; break;
			case 4: st = System::Drawing::FontStyle::Underline; break;
			case 8: st = System::Drawing::FontStyle::Strikeout; break;
			}
		}

		GraphicsUnit gu;
		switch (_wtoi(unit1))
		{
		case 0: gu = System::Drawing::GraphicsUnit::World; break;
		case 1: gu = System::Drawing::GraphicsUnit::Display; break;
		case 2: gu = System::Drawing::GraphicsUnit::Pixel; break;
		case 3: gu = System::Drawing::GraphicsUnit::Point; break;
		case 4: gu = System::Drawing::GraphicsUnit::Inch; break;
		case 5: gu = System::Drawing::GraphicsUnit::Document; break;
		case 6: gu = System::Drawing::GraphicsUnit::Millimeter; break;
		}

		using namespace System::Runtime::InteropServices;
		char* g = (char*)(void*)Marshal::StringToHGlobalAnsi(gdi);

		char* i = (char*)(void*)Marshal::StringToHGlobalAnsi(isv);

		font = gcnew System::Drawing::Font(f, (float)s, st, gu, atoi(g), atoi(i));

		delete[] size1;
		delete[] style1;
		delete[] unit1;
		delete f;
	}
	delete family;
	delete sizes;
	delete style;
	delete unit;
	delete gdi;
	delete isv;

	return font;
}

void save_font(FontDialog^ SetFont)
{
	String^ family = (SetFont->Font->FontFamily)->ToString();
	family = family->Remove(0, 18);
	family = family->Remove(family->Length - 1);
	String^ size = SetFont->Font->Size.ToString();
	String^ style;
	switch (SetFont->Font->Style)
	{
	case  System::Drawing::FontStyle::Regular: style = "0"; break;
	case  System::Drawing::FontStyle::Bold: style = "1"; break;
	case  System::Drawing::FontStyle::Italic: style = "2"; break;
	case  System::Drawing::FontStyle::Underline: style = "4"; break;
	case  System::Drawing::FontStyle::Strikeout: style = "8"; break;
	}
	String^ unit;
	switch (SetFont->Font->Unit)
	{
	case System::Drawing::GraphicsUnit::World: unit = "0"; break;
	case System::Drawing::GraphicsUnit::Display: unit = "1"; break;
	case System::Drawing::GraphicsUnit::Pixel: unit = "2"; break;
	case System::Drawing::GraphicsUnit::Point: unit = "3"; break;
	case System::Drawing::GraphicsUnit::Inch: unit = "4"; break;
	case System::Drawing::GraphicsUnit::Document: unit = "5"; break;
	case System::Drawing::GraphicsUnit::Millimeter: unit = "6"; break;
	}
	String^ gdi = SetFont->Font->GdiCharSet.ToString();
	String^ isv = SetFont->Font->GdiVerticalFont.ToString();

	Filee::FileN^ fon = gcnew Filee::FileN;
	int len;
	int q;
	if (style != nullptr)
		len = family->Length + size->Length + style->Length + unit->Length + gdi->Length + isv->Length;
	else
		len = family->Length + size->Length + 1 + unit->Length + gdi->Length + isv->Length;

	q = 5;
	fon->file = gcnew array<unsigned char>(len + 5);
	int j = 0;

	for (int k = 0; k < family->Length; k++)
	{
		fon->file[j] = family[k];
		j++;
	}
	fon->file[j] = '\n';
	j++;

	for (int k = 0; k < size->Length; k++)
	{
		if (size[k] == ',')
		{
			fon->file[j] = '.';
			j++;
			continue;
		}
		fon->file[j] = size[k];
		j++;
	}
	fon->file[j] = '\n';
	j++;

	if (style != nullptr)
	{
		for (int k = 0; k < style->Length; k++)
		{
			fon->file[j] = style[k];
			j++;
		}
		fon->file[j] = '\n';
		j++;
	}
	else
	{
		fon->file[j] = '-';
		j++;
		fon->file[j] = '\n';
		j++;
	}

	for (int k = 0; k < unit->Length; k++)
	{
		fon->file[j] = unit[k];
		j++;
	}
	fon->file[j] = '\n';
	j++;

	for (int k = 0; k < gdi->Length; k++)
	{
		fon->file[j] = gdi[k];
		j++;
	}
	fon->file[j] = '\n';
	j++;

	for (int k = 0; k < isv->Length; k++)
	{
		fon->file[j] = isv[k];
		j++;
	}

	File::Delete("font");
	//	remove("font");
	fon->writef("font");
}

void setsizes(Size^ s, Panel^ PicPanel, Panel^ OpenFilePanel, Panel^ DescrFilePanel, Panel^ PicBoxPanel,
	Label^ ImageSize, Label^ ImageVolume, Label^ MaxCryptSize, Label^ FileName,
	Label^ DecryptedFileName, PictureBox^ PicBox, Label^ ss, TextBox^ tb, ProgressBar^ pr)
{
	PicPanel->Left = 218;
	PicPanel->Width = s->Width - 218 - 19;
	PicPanel->Top = 3;
	PicPanel->Height = s->Height - 3 - 42;

	PicBox->Left = 2;
	PicBox->Width = PicPanel->Width - 12;
	PicBox->Top = 2;
	PicBox->Height = PicPanel->Height - 81;

	ss->Top = OpenFilePanel->Height - 74;
	ss->Left = OpenFilePanel->Width - 212;

	tb->Top = OpenFilePanel->Height - 74;
	tb->Left = OpenFilePanel->Width - tb->Width;

	MaxCryptSize->Top = PicPanel->Height - 71;
	MaxCryptSize->Left = 3;
	ImageVolume->Top = PicPanel->Height - 71;
	ImageVolume->Left = MaxCryptSize->MaximumSize.Width + 10;
	ImageSize->Top = PicPanel->Height - 71;
	ImageSize->Left = ImageVolume->Left + ImageVolume->MaximumSize.Width + 10;

	PicBoxPanel->Left = 3;
	PicBoxPanel->Width = PicPanel->Width - 8;
	PicBoxPanel->Top = 3;
	PicBoxPanel->Height = PicPanel->Height - 77;

	/*pr->Left = PicPanel->Width - 276;
	pr->Top = PicPanel->Height - 26;*/
}
