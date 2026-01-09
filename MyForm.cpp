#include "MyForm.h"
#include <new>
#include <ctime>

using namespace System;
using namespace System::Windows::Forms;

[STAThreadAttribute]
void main(array<String^>^ args)
{
	Application::EnableVisualStyles();
	Application::SetCompatibleTextRenderingDefault(false);

	Stegan::MyForm form;
	Application::Run(% form);
}

System::Void Stegan::MyForm::MyForm_Load(System::Object^ sender, System::EventArgs^ e)
{
	in_progress = 0;
	// инициализация файловых классов
	i_f = gcnew Filee::FileN();
	o_f = gcnew Filee::FileN();
	Screen^ scr = Screen::PrimaryScreen;
	Rectangle r = scr->Bounds;
	this->SetDesktopLocation((r.Width - ((r.Height * 0.6) * 1.78)) / 2, (r.Height - (r.Height * 0.58)) / 2);
	this->SetClientSizeCore((r.Height * 0.6) * 1.78, r.Height * 0.58);

	setsizes(this->Size, panel1, panel2, panel3, PicBoxPanel,
		ImageSize, ImageVolume, MaxCryptSize, FileName,
		DecryptedFileName, PicBox, label, BitStep, LabProgr);

	general = gcnew Color;
	toolbox = gcnew Color;
	pictext = gcnew Color;
	picfon = gcnew Color;
	text = gcnew Color;

	bool openly = false;

	FileStream^ fs;
	try
	{
		fs = File::Open("set.ini", FileMode::Open);
		openly = true;
	}
	catch (IO::FileNotFoundException^)
	{
		general = Color::FromArgb(50, 50, 53);
		toolbox = Color::Gray;
		picfon = Color::FromArgb(33, 33, 33);
		pictext = Color::FromArgb(28, 28, 28);
		text = Color::AntiqueWhite;
		workingd = Directory::GetCurrentDirectory();
		openly = false;
	}
	
	bool dark_light;
	if (openly)
	{
		BinaryReader rd(fs);
		try
		{
			dark_light = rd.ReadBoolean();
		}
		catch (IO::EndOfStreamException^)
		{
			dark_light = 0;
		}

		switch (dark_light)
		{
		case 0:
			general = Color::FromArgb(50, 50, 53);
			toolbox = Color::Gray;
			picfon = Color::FromArgb(33, 33, 33);
			pictext = Color::FromArgb(28, 28, 28);
			text = Color::AntiqueWhite;
			break;
		case 1:
			general = Color::FloralWhite;
			toolbox = Color::FromArgb(192, 192, 192);
			picfon = Color::FromArgb(224, 224, 224);
			pictext = Color::FromArgb(192, 192, 192);
			text = Color::Black;
			break;
		}

		try
		{
			keysave = rd.ReadBoolean();
		}
		catch (IO::EndOfStreamException^)
		{
			keysave = 0;
		}

		try
		{
			workingd = rd.ReadString();
		}
		catch (IO::EndOfStreamException^)
		{
			workingd = Directory::GetCurrentDirectory();
		}
		
		rd.Close();
		fs->Close();
	}
	
	

	this->BackColor = Color::FromArgb(general->R, general->G, general->B);
	EncryptFileToolStrip->BackColor = Color::FromArgb(toolbox->R, toolbox->G, toolbox->B);
	PicBoxPanel->BackColor = Color::FromArgb(pictext->R, pictext->G, pictext->B);
	PicBox->BackColor = Color::FromArgb(picfon->R, picfon->G, picfon->B);

	font = load_font();

	label->BackColor = Color::FromArgb(general->R, general->G, general->B);
	label->ForeColor = Color::FromArgb(text->R, text->G, text->B);

	// заполнение форм главного экрана
	
	ImageSize->Text = "";
	ImageSize->ForeColor = Color::FromArgb(text->R, text->G, text->B);
	ImageSize->BackColor = Color::FromArgb(general->R, general->G, general->B);
	ImageSize->BorderStyle = BorderStyle::None;

	ImageVolume->Text = "";
	ImageVolume->ForeColor = Color::FromArgb(text->R, text->G, text->B);
	ImageVolume->BackColor = Color::FromArgb(general->R, general->G, general->B);
	ImageVolume->BorderStyle = BorderStyle::None;

	MaxCryptSize->Text = "";
	MaxCryptSize->ForeColor = Color::FromArgb(text->R, text->G, text->B);
	MaxCryptSize->BackColor = Color::FromArgb(general->R, general->G, general->B);
	MaxCryptSize->BorderStyle = BorderStyle::None;

	FileName->Text = "";
	FileName->ForeColor = Color::FromArgb(text->R, text->G, text->B);
	FileName->BackColor = Color::FromArgb(general->R, general->G, general->B);
	FileName->BorderStyle = BorderStyle::None;

	DecryptedFileName->Text = "";
	DecryptedFileName->ForeColor = Color::FromArgb(text->R, text->G, text->B);
	DecryptedFileName->BackColor = Color::FromArgb(general->R, general->G, general->B);
	DecryptedFileName->BorderStyle = BorderStyle::None;

	label->Font = font;
	ImageSize->Font = font;
	ImageVolume->Font = font;
	MaxCryptSize->Font = font;
	FileName->Font = font;
	DecryptedFileName->Font = font;
	SaveBut->Font = font;
	Descrypt->Font = font;
	Encrypt->Font = font;
	Abort->Font = font;

	SaveBut->Enabled = 0;
	Descrypt->Enabled = 0;
	Encrypt->Enabled = 0;
	Abort->Enabled = 0;
	LabProgr->Hide();

	srand(time(0)); 
	int pred = rand() % 6 + 14;
	Char kk;
	for (int i = 0; i < pred; i++)
	{
		do { kk = (rand() % 58) + 65; } while (kk >= 91 && kk <= 97);
		tempbmp += Char(kk);
	}
	tempbmp += ".bmp";
	tempbmp = workingd + "\\" + tempbmp;

	//LabProgr->Hide();
}

////////////////////////////////////////
///////<код кнопки "зашифровать">///////
////////////////////////////////////////
System::Void Stegan::MyForm::Encrypt_MouseDown(System::Object^ sender, System::Windows::Forms::MouseEventArgs^ e)
{
	if (image.get_st_op() != 1)
	{
		MessageBox::Show("Ошибка! Нет открытого BMP изображения");
		return;
	}
	if (i_f->get_op() == 0)
	{
		MessageBox::Show("Ошибка! Нет файла для шифрования");
		return;
	}

	System::Drawing::Size^ s = image.get_size();
	if (((s->Width * s->Height * 3) / 8 / sstep) < i_f->size)
	{
		MessageBox::Show("Файл слишком велик для\n помещения в данное изображение");
		return;
	}

	temp_bitmap = gcnew Bitmap(image.get_name());
	PicBox->Image = temp_bitmap;

	in_progress = 1;
	th_cr = gcnew Threader_Cry();
	th_cr->set_enc(image.retbmp(), s->Width * s->Height * 3, i_f, sstep);
	thread = gcnew Thread(gcnew ThreadStart(th_cr->start_enc));
	thread->Start();
}

////////////////////////////////////////
///////<код кнопки "расшифровать">//////
////////////////////////////////////////
System::Void Stegan::MyForm::Descrypt_Click(System::Object^ sender, System::EventArgs^ e)
{
	if (cr.get_enrc() == 0)
	{
		OpenKey->FileName = "";
		OpenKey->Title = "Открыть файл ключа";
		OpenKey->Filter = "Key files *.kkey|*.kkey";
		OpenKey->ShowHelp = true;
		if (OpenKey->ShowDialog() == System::Windows::Forms::DialogResult::Cancel) return;
	}

	System::Drawing::Size^ s = image.get_size();

	temp_bitmap = gcnew Bitmap(image.get_name());
	PicBox->Image = temp_bitmap;
	in_progress = 1;

	th_cr = gcnew Threader_Cry();
	th_cr->set_dec(image.retbmp(), s->Width * s->Height * 3, o_f, OpenKey->FileName);
	ThreadStart^ ths = gcnew ThreadStart(th_cr->start_desc);
	thread = gcnew Thread(ths);
	thread->Start();
}

////////////////////////////////////////
//////<код кнопки "сохранить файл">/////
////////////////////////////////////////
System::Void Stegan::MyForm::SaveBut_Click(System::Object^ sender, System::EventArgs^ e)
{
	if (o_f->file != nullptr)
	{
		SaveFile->Title = "Сохранить файл как...";
		SaveFile->OverwritePrompt = true;
		SaveFile->CheckPathExists = true;
		SaveFile->Filter = "All files *.*|*.*";
		SaveFile->ShowHelp = true;
		SaveFile->FileName = o_f->name;
		if (SaveFile->ShowDialog() == System::Windows::Forms::DialogResult::Cancel) return;

		if (o_f->writef(SaveFile->FileName) != 0)
		{
			MessageBox::Show("Ошибка сохранения файла");
			return;
		}

		Directory::SetCurrentDirectory(workingd);

		MessageBox::Show("Файл успешно сохранён");
	}
}

////////////////////////////////////////
//////////<код закрытия формы>//////////
////////////////////////////////////////
System::Void Stegan::MyForm::MyForm_FormClosed(System::Object^ sender, System::Windows::Forms::FormClosedEventArgs^ e)
{
	if (thread)
	{
		if (MessageBox::Show("Отменить процесс шифрования?", "Отменить?",
			System::Windows::Forms::MessageBoxButtons::OK
			| System::Windows::Forms::MessageBoxButtons::OKCancel)
			== System::Windows::Forms::DialogResult::OK)
		{
			thread->Abort();
			Abort->Enabled = 0;

			if (image.get_st_op())
			{
				String^ t = image.get_name();
				image.clear(PicBox);
				image.open(t, 1);
				image.show(PicBox);
				o_f->close();
			}

			cr.crash_clear();
			delete thread;
			delete temp_bitmap;
		}
	}

	image.clear(PicBox);
	cr.clear();
	try
	{
		File::Delete(tempbmp);
	}
	catch (System::ArgumentException^){}
	catch (System::ArgumentNullException^){}
	catch (System::IO::DirectoryNotFoundException^){}

	if (i_f->isopen == 1)
		i_f->close();
	if (o_f->isdescr == 1)
		o_f->close();
	delete i_f;
	delete o_f;
}

////////////////////////////////////////
///////////<открыть BMP файл>///////////
////////////////////////////////////////
System::Void Stegan::MyForm::toolStripButton1_Click(System::Object^ sender, System::EventArgs^ e)
{
	openBMP->Filter = "Image Files *.BMP|*.BMP";
	openBMP->FileName = "";
	if (openBMP->ShowDialog() == System::Windows::Forms::DialogResult::Cancel) return;
	PicBox->ResetBackColor();

	if (image.get_st_op() == 1)
	{
		image.clear(PicBox);
		File::Delete(tempbmp);
	}

	BitStep->Text = "1";
	sstep = System::Convert::ToInt32(BitStep->Text);

	if (image.open(openBMP->FileName, sstep) == 1)
	{
		MessageBox::Show("Ошибка! Изображение должно состоять из\n24-х разрядных пикселов");
		return;
	}
	
	image.show(PicBox);
	if (o_f->isdescr == 1)
		o_f->close();

	DecryptedFileName->Text = " ";
	DecryptedFileName->BackColor = Color::FromArgb(general->R, general->G, general->B);
	DecryptedFileName->BorderStyle = BorderStyle::None;

	ImageSize->Text = image.get_im_size();
	ImageSize->BorderStyle = BorderStyle::Fixed3D;

	ImageVolume->Text = image.get_im_volume();
	ImageVolume->BorderStyle = BorderStyle::Fixed3D;

	MaxCryptSize->Text = image.get_max_cr_size();
	MaxCryptSize->BorderStyle = BorderStyle::Fixed3D;

	SaveBut->Enabled = 0;
	if (i_f->get_op() == 0)
		Encrypt->Enabled = 0;
	else
		Encrypt->Enabled = 1;
	Descrypt->Enabled = 1;

	BMPNAME = openBMP->FileName;
	Directory::SetCurrentDirectory(workingd);
}

////////////////////////////////////////
//////<открыть файл для шифрования>/////
////////////////////////////////////////
System::Void Stegan::MyForm::открытьToolStripButton_Click(System::Object^ sender, System::EventArgs^ e)
{
	OpenFile->Filter = "All|*.*";
	OpenFile->FileName = "";
	if (OpenFile->ShowDialog() == System::Windows::Forms::DialogResult::Cancel) return;
	if (i_f->openf(OpenFile->FileName) != 0)
		MessageBox::Show("Ошибка открытия файла");

	FileName->Text = i_f->name;
	FileName->Text += "\n" + i_f->size.ToString() + " байт";
	FileName->BorderStyle = BorderStyle::Fixed3D;
	FileName->BackColor = Color::FromArgb(picfon->R, picfon->G, picfon->B);

	if (image.get_st_op() == 0)
		Encrypt->Enabled = 0;
	else
		Encrypt->Enabled = 1;

	Directory::SetCurrentDirectory(workingd);
}

////////////////////////////////////////
////////<сохранение изображения>////////
////////////////////////////////////////
System::Void Stegan::MyForm::сохранитьToolStripButton_Click(System::Object^ sender, System::EventArgs^ e)
{
	if (PicBox->Image != nullptr)
	{
		if (image.get_st_en() == 1)
		{
			String^ keyfn;
			if (!keysave)
			{
				SaveKey->FileName = openBMP->FileName;
				SaveKey->Title = "Сохранить ключ";
				SaveKey->OverwritePrompt = true;
				SaveKey->CheckPathExists = true;
				SaveKey->Filter = "Key files *.kkey|*.kkey";
				SaveKey->ShowHelp = true;
				if (SaveKey->ShowDialog() == System::Windows::Forms::DialogResult::Cancel) return;
				keyfn = SaveKey->FileName;
			}
			else
			{
				String^ temp = BMPNAME;
				for (int i = temp->Length - 1; temp[i] != '.'; i--)
					temp->Remove(i);
				keyfn = temp;
				keyfn += ".kkey";
			}
			FileStream^ fs;
			fs = File::Open(keyfn, FileMode::Create);
			BinaryWriter fwr(fs);
			fwr.Write(cr.get_size());
			fwr.Write(cr.get_name());
			fwr.Write(cr.get_step());
			fwr.Close();
			fs->Close();
		}
		if (image.get_st_ch() == 1)
		{
			if (MessageBox::Show("Перезаписать файл " + BMPNAME + "?", "Заменить?",
				System::Windows::Forms::MessageBoxButtons::OK
				| System::Windows::Forms::MessageBoxButtons::OKCancel)
				== System::Windows::Forms::DialogResult::OK)
			{
				image.write(BMPNAME);
				MessageBox::Show("Изображение успешно сохранено");
			}
		}

		Directory::SetCurrentDirectory(workingd);
	}
}

////////////////////////////////////////
/////<сохранение копии изображения>/////
////////////////////////////////////////
System::Void Stegan::MyForm::toolStripButton2_Click(System::Object^ sender, System::EventArgs^ e)
{
	if (PicBox->Image != nullptr)
	{
		SaveBMP->FileName = openBMP->FileName;
		SaveBMP->Title = "Сохранить изображение как...";
		SaveBMP->OverwritePrompt = true;
		SaveBMP->CheckPathExists = true;
		SaveBMP->Filter = "Image Files(*.BMP)|*.BMP";
		SaveBMP->ShowHelp = true;
		if (SaveBMP->ShowDialog() == System::Windows::Forms::DialogResult::Cancel) return;

		image.writeAs(SaveBMP->FileName);

		if (image.get_st_en() == 1)
		{
			String^ keyfn;
			if (!keysave)
			{
				SaveKey->Title = "Сохранить ключ";
				SaveKey->FileName = SaveBMP->FileName;
				SaveKey->OverwritePrompt = true;
				SaveKey->CheckPathExists = true;
				SaveKey->Filter = "Key files *.kkey|*.kkey";
				SaveKey->ShowHelp = true;
				if (SaveKey->ShowDialog() == System::Windows::Forms::DialogResult::Cancel) return;
				keyfn = SaveKey->FileName;
			}
			else
			{
				String^ temp = SaveBMP->FileName;
				for (int i = temp->Length - 1; temp[i] != '.'; i--)
					temp->Remove(i);
				keyfn = temp;
				keyfn += ".kkey";
			}
			FileStream^ fs;
			fs = File::Open(keyfn, FileMode::Create);
			BinaryWriter fwr(fs);
			fwr.Write(cr.get_size());
			fwr.Write(cr.get_name());
			fwr.Write(cr.get_step());
			fwr.Close();
			fs->Close();
		}

		Directory::SetCurrentDirectory(workingd);

		MessageBox::Show("Изображение успешно сохранено");
	}
}

////////////////////////////////////////
//////////<закрыть изображение>/////////
////////////////////////////////////////
System::Void Stegan::MyForm::toolStripButton3_Click(System::Object^ sender, System::EventArgs^ e)
{
	image.clear(PicBox);
	File::Delete(tempbmp);
	cr.clear();

	ImageSize->Text = "";
	ImageSize->BorderStyle = BorderStyle::None;

	ImageVolume->Text = "";
	ImageVolume->BorderStyle = BorderStyle::None;

	MaxCryptSize->Text = "";
	MaxCryptSize->BorderStyle = BorderStyle::None;

	DecryptedFileName->Text = "";
	DecryptedFileName->BackColor = Color::FromArgb(general->R, general->G, general->B);
	DecryptedFileName->BorderStyle = BorderStyle::None;

	if (o_f->isdescr == 1)
		o_f->close();

	SaveBut->Enabled = 0;
	Descrypt->Enabled = 0;
	Encrypt->Enabled = 0;

	Directory::SetCurrentDirectory(workingd);
}

////////////////////////////////////////
//////////<закрыть файл>/////////
////////////////////////////////////////
System::Void Stegan::MyForm::toolStripButton4_Click(System::Object^ sender, System::EventArgs^ e)
{
	i_f->close();
	FileName->Text = "";
	FileName->BackColor = Color::FromArgb(general->R, general->G, general->B);
	FileName->BorderStyle = BorderStyle::None;
}

////////////////////////////////////////
////////////<изменить шрифт>////////////
////////////////////////////////////////
System::Void Stegan::MyForm::toolStripButton5_Click(System::Object^ sender, System::EventArgs^ e)
{
	do
	{
		SetFont->ShowDialog();
		font = SetFont->Font;
		if (font->Size > 13)
		{
			MessageBox::Show("Слишком большой шрифт");
			continue;
		}
	} while (font->Size > 13);


	save_font(SetFont);

	label->Font = font;
	ImageSize->Font = font;
	ImageVolume->Font = font;
	MaxCryptSize->Font = font;
	FileName->Font = font;
	DecryptedFileName->Font = font;
	SaveBut->Font = font;
	Descrypt->Font = font;
	Encrypt->Font = font;

	Directory::SetCurrentDirectory(workingd);
}

////////////////////////////////////////
//////<вычисление размеров элементов////
//при изменении размера главного окна>//
////////////////////////////////////////
System::Void Stegan::MyForm::MyForm_Resize(System::Object^ sender, System::EventArgs^ e)
{
	setsizes(this->Size, panel1, panel2, panel3, PicBoxPanel,
		ImageSize, ImageVolume, MaxCryptSize, FileName,
		DecryptedFileName, PicBox, label, BitStep, LabProgr);

	if (in_progress)
	{
		if (image.retbmp() == nullptr)
			return;
		if (image.get_size()->Width >= PicBox->Width)
			PicBox->SizeMode = PictureBoxSizeMode::Zoom;
		else if (image.get_size()->Width < PicBox->Width)
			PicBox->SizeMode = PictureBoxSizeMode::CenterImage;
		PicBox->Image = temp_bitmap;
	}
	else
		image.show(PicBox);
}

System::Void Stegan::MyForm::BitStep_KeyPress(System::Object^ sender, System::Windows::Forms::KeyPressEventArgs^ e)
{
	String^ TorZ = Globalization::NumberFormatInfo::CurrentInfo->NumberDecimalSeparator;
	bool TZFound = false; // Разделительный знак найден
	if (Char::IsDigit(e->KeyChar) == true) return;
	if (e->KeyChar == (char)Keys::Back) return;
	if (BitStep->Text->IndexOf(TorZ) != -1)
		TZFound = true;
	if (TZFound == true) { e->Handled = true; return; }
	e->Handled = true;
}

System::Void Stegan::MyForm::BitStep_KeyUp(System::Object^ sender, System::Windows::Forms::KeyEventArgs^ e)
{
	if (BitStep->Text->Length != 0)
	{
		sstep = System::Convert::ToInt32(BitStep->Text);
		if (sstep == 0)
		{
			BitStep->Clear();
			return;
		}
		image.changemaxfiles(sstep);
		MaxCryptSize->Text = image.get_max_cr_size();
	}
}

System::Void Stegan::MyForm::Abort_Click(System::Object^ sender, System::EventArgs^ e)
{
	if (thread)
		thread->Abort();
	
	Directory::SetCurrentDirectory(workingd);

	Abort->Enabled = 0;

	if (image.get_st_op())
	{
		String^ t = image.get_name();
		image.clear(PicBox);
		image.open(t, 1);
		image.show(PicBox);
		o_f->close();
	}

	cr.crash_clear();

	LabProgr->Hide();
	EncryptFileToolStrip->Enabled = 1;
	BitStep->Enabled = 1;
	Encrypt->Enabled = 1;
	Descrypt->Enabled = 1;
	if (o_f->get_op() == 1)
		SaveBut->Enabled = 1;
	delete thread;
	delete temp_bitmap;
	MessageBox::Show("Операция отменена");
	return System::Void();
}
