#pragma once
#include "Converter.h"
#include "opening.h"
#include "Crypt.h"
#include "process.h"

namespace Stegan {
	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;
	using namespace System::IO;
	using namespace System::Security::Cryptography;
	using namespace System::Threading;

	/// <summary>
	/// Сводка для MyForm
	/// </summary>
	public ref class MyForm : public System::Windows::Forms::Form
	{
	public:
		MyForm(void)
		{
			InitializeComponent();
			//
			//TODO: добавьте код конструктора
			//
		}

	protected:
		/// <summary>
		/// Освободить все используемые ресурсы.
		/// </summary>
		~MyForm()
		{
			if (components)
			{
				delete components;
			}
		}
	public:
		static Crypt::CryptR cr;
		static Bt::bt image;
		static Filee::FileN^ i_f;
		static Filee::FileN^ o_f;
		String^ BMPNAME;
		static String^ workingd;
		static String^ tempbmp;
		System::Drawing::Font^ font;
		static int sstep;
		Thread^ thread;
		
		static Bitmap^ temp_bitmap;

		bool keysave;
		Color^ general;
		Color^ toolbox;
		Color^ pictext;
		Color^ picfon;
		Color^ text;
		static bool in_progress;
		

	private: System::Windows::Forms::Panel^ panel2;
	private: System::Windows::Forms::Label^ FileName;
	private: static System::Windows::Forms::ToolStrip^ EncryptFileToolStrip;


	private: System::Windows::Forms::ToolStripButton^ toolStripButton1;
	private: System::Windows::Forms::ToolStripButton^ открытьToolStripButton;
	private: System::Windows::Forms::ToolStripSeparator^ toolStripSeparator1;
	private: System::Windows::Forms::ToolStripButton^ сохранитьToolStripButton;
	private: System::Windows::Forms::ToolStripButton^ toolStripButton2;
	private: System::Windows::Forms::ToolStripSeparator^ toolStripSeparator2;
	private: System::Windows::Forms::ToolStripButton^ toolStripButton3;
	private: System::Windows::Forms::ToolStripButton^ toolStripButton4;
	private: System::Windows::Forms::ToolStripSeparator^ toolStripSeparator3;
	private: System::Windows::Forms::ToolStripButton^ toolStripButton5;
	private: static System::Windows::Forms::Button^ Encrypt;

	private: System::Windows::Forms::Panel^ panel3;
	private: static System::Windows::Forms::Button^ Descrypt;
	private: static System::Windows::Forms::Button^ SaveBut;
	private: static System::Windows::Forms::Label^ DecryptedFileName;

	private: System::Windows::Forms::Panel^ panel1;
	private: System::Windows::Forms::Panel^ PicBoxPanel;
	private: static System::Windows::Forms::PictureBox^ PicBox;

	private: System::Windows::Forms::Label^ ImageVolume;
	private: System::Windows::Forms::Label^ ImageSize;
	private: System::Windows::Forms::Label^ MaxCryptSize;

	private: System::Windows::Forms::OpenFileDialog^ openBMP;
	private: System::Windows::Forms::OpenFileDialog^ OpenFile;
	private: System::Windows::Forms::SaveFileDialog^ SaveBMP;
	private: System::Windows::Forms::SaveFileDialog^ SaveFile;
	private: System::Windows::Forms::FontDialog^ SetFont;
	private: System::Windows::Forms::Label^ label;

	private: System::Windows::Forms::SaveFileDialog^ SaveKey;
	private: System::Windows::Forms::OpenFileDialog^ OpenKey;
	private: static System::Windows::Forms::TextBox^ BitStep;
	private: static System::Windows::Forms::ProgressBar^ LabProgr;
	private: static System::Windows::Forms::Button^ Abort;

	private:
		/// <summary>
		/// Обязательная переменная конструктора.
		/// </summary>
		System::ComponentModel::Container ^components;

	//***********************************************************************//
	// объявление делегатов и их функций, для управления 
	// пользовательским интерфейсом из разных потоков
	//***********************************************************************//
	public: delegate void NotifyCallBack(int o);
	public:
		static void Enable_Encr_but(int o)
		{	Encrypt->Enabled = o;	}
		static void Enable_Descr_but(int o)
		{	Descrypt->Enabled = o;	}
		static void Enable_Save_but(int o)
		{	SaveBut->Enabled = o;	}
		static void Enable_tb(int o)
		{	BitStep->Enabled = o;	}
		static void Enable_ts(int o)
		{	EncryptFileToolStrip->Enabled = o;	}
		static void Enable_abort(int o)
		{	Abort->Enabled = o;		}
		static void Show_PB(int o)
		{
			if (o == 1)
				LabProgr->Show();
			else 
				LabProgr->Hide();
		}
	
	public: delegate void LabelCallBack(String^ text);
	public:
		static void set_text(String^ text)
		{	DecryptedFileName->Text = text;	}
	
	//**********************************************************//
	// класс с методами для создания отдельного потока шифрования
	public:
		ref class Threader_Cry
		{
		private:
			static Bitmap^ bitmap;
			static LL nn;
			static Filee::FileN^ file;
			static int step_;
			static String^ key;
			static NotifyCallBack^ encrypt_b;
			static NotifyCallBack^ descrypt_b;
			static NotifyCallBack^ save_b;
			static NotifyCallBack^ tb;
			static NotifyCallBack^ ts;
			static NotifyCallBack^ ab;
			static NotifyCallBack^ show_pb;
			static LabelCallBack^ lb;

		public:
			~Threader_Cry()
			{
				delete bitmap;
				delete file;
				delete encrypt_b;
				delete descrypt_b;
				delete save_b;
				delete tb;
				delete ts;
				delete show_pb;
				delete lb;
			}
			static void set_enc(Bitmap^ bmp, LL n, Filee::FileN^ f, int step)
			{
				bitmap = bmp;
				nn = n;
				file = f;
				step_ = step;
			}
			static void set_dec(Bitmap^ bmp, LL n, Filee::FileN^ f, String^ keyfn)
			{
				bitmap = bmp;
				nn = n;
				file = f;
				key = keyfn;
			}

			static void start_enc()
			{
				bool have_been_enabled = 0;
				if (SaveBut->Enabled == 1)
					have_been_enabled = 1;
				encrypt_b = gcnew NotifyCallBack(Enable_Encr_but);
				descrypt_b = gcnew NotifyCallBack(Enable_Descr_but);
				save_b = gcnew NotifyCallBack(Enable_Save_but);
				tb = gcnew NotifyCallBack(Enable_tb);
				ts = gcnew NotifyCallBack(Enable_ts);
				ab = gcnew NotifyCallBack(Enable_abort);
				show_pb = gcnew NotifyCallBack(Show_PB);

				LabProgr->Invoke(show_pb, 1);
				EncryptFileToolStrip->Invoke(ts, 0);
				BitStep->Invoke(tb, 0);
				Encrypt->Invoke(encrypt_b, 0);
				Descrypt->Invoke(descrypt_b, 0);
				SaveBut->Invoke(save_b, 0);
				Abort->Invoke(ab, 1);
				if (cr.encrypt(bitmap, nn, file, step_, LabProgr) == 3)
				{
					Directory::SetCurrentDirectory(workingd);
					LabProgr->Invoke(show_pb, 0);
					EncryptFileToolStrip->Invoke(ts, 1); 
					BitStep->Invoke(tb, 1);
					Encrypt->Invoke(encrypt_b, 1);
					Descrypt->Invoke(descrypt_b, 1);
					Abort->Invoke(ab, 0);
					if (have_been_enabled)
						SaveBut->Invoke(save_b, 1);
					delete temp_bitmap;
					in_progress = 0;
					MessageBox::Show("Ошибка в шифровании данных");
					return;
				}
				
				if (image.get_st_en() == 0)
				{
					image.writeAs(tempbmp);
					image.clear(PicBox);
					image.open(tempbmp, sstep);
				}


				image.show(PicBox);

				image.set_st_en(1);
				image.set_st_ch(1);

				Directory::SetCurrentDirectory(workingd);

				LabProgr->Invoke(show_pb, 0);
				EncryptFileToolStrip->Invoke(ts, 1);
				BitStep->Invoke(tb, 1);
				Encrypt->Invoke(encrypt_b, 1);
				Descrypt->Invoke(descrypt_b, 1);
				Abort->Invoke(ab, 0);
				if (have_been_enabled)
					SaveBut->Invoke(save_b, 1);
				delete temp_bitmap;
				in_progress = 0;
				MessageBox::Show("Файл зашифрован");

			}
			static void start_desc()
			{
				encrypt_b = gcnew NotifyCallBack(Enable_Encr_but);
				descrypt_b = gcnew NotifyCallBack(Enable_Descr_but);
				save_b = gcnew NotifyCallBack(Enable_Save_but);
				tb = gcnew NotifyCallBack(Enable_tb);
				ts = gcnew NotifyCallBack(Enable_ts);
				ab = gcnew NotifyCallBack(Enable_abort);
				show_pb = gcnew NotifyCallBack(Show_PB);
				lb = gcnew LabelCallBack(set_text);

				LabProgr->Invoke(show_pb, 1);
				EncryptFileToolStrip->Invoke(ts, 0);
				BitStep->Invoke(tb, 0);
				Encrypt->Invoke(encrypt_b, 0);
				Descrypt->Invoke(descrypt_b, 0);
				SaveBut->Invoke(save_b, 0);
				Abort->Invoke(ab, 1);

				if (cr.descrypt(image.retbmp(), nn, file, key, LabProgr) != 0)
				{
					Directory::SetCurrentDirectory(workingd);
					LabProgr->Invoke(show_pb, 0);
					EncryptFileToolStrip->Invoke(ts, 1);
					BitStep->Invoke(tb, 1);
					Encrypt->Invoke(encrypt_b, 1);
					Descrypt->Invoke(descrypt_b, 1);
					Abort->Invoke(ab, 0);
					delete temp_bitmap;
					in_progress = 0;
					MessageBox::Show("Ошибка расшифровки");
					return;
				}

				image.show(PicBox);

				LabProgr->Invoke(show_pb, 0);
				EncryptFileToolStrip->Invoke(ts, 1);
				BitStep->Invoke(tb, 1);
				Encrypt->Invoke(encrypt_b, 1);
				Descrypt->Invoke(descrypt_b, 1);
				SaveBut->Invoke(save_b, 1);
				Abort->Invoke(ab, 0);
				Directory::SetCurrentDirectory(workingd);
				delete temp_bitmap;
				in_progress = 0;
				DecryptedFileName->Invoke(lb, file->name);
				MessageBox::Show("Файл успешно извлечён");
			}
		};
		public: Threader_Cry^ th_cr;

#pragma region Windows Form Designer generated code
		/// <summary>
		/// Требуемый метод для поддержки конструктора — не изменяйте 
		/// содержимое этого метода с помощью редактора кода.
		/// </summary>
		void InitializeComponent(void)
		{
			System::ComponentModel::ComponentResourceManager^ resources = (gcnew System::ComponentModel::ComponentResourceManager(MyForm::typeid));
			this->panel2 = (gcnew System::Windows::Forms::Panel());
			this->BitStep = (gcnew System::Windows::Forms::TextBox());
			this->FileName = (gcnew System::Windows::Forms::Label());
			this->label = (gcnew System::Windows::Forms::Label());
			this->EncryptFileToolStrip = (gcnew System::Windows::Forms::ToolStrip());
			this->toolStripButton1 = (gcnew System::Windows::Forms::ToolStripButton());
			this->открытьToolStripButton = (gcnew System::Windows::Forms::ToolStripButton());
			this->toolStripSeparator1 = (gcnew System::Windows::Forms::ToolStripSeparator());
			this->сохранитьToolStripButton = (gcnew System::Windows::Forms::ToolStripButton());
			this->toolStripButton2 = (gcnew System::Windows::Forms::ToolStripButton());
			this->toolStripSeparator2 = (gcnew System::Windows::Forms::ToolStripSeparator());
			this->toolStripButton3 = (gcnew System::Windows::Forms::ToolStripButton());
			this->toolStripButton4 = (gcnew System::Windows::Forms::ToolStripButton());
			this->toolStripSeparator3 = (gcnew System::Windows::Forms::ToolStripSeparator());
			this->toolStripButton5 = (gcnew System::Windows::Forms::ToolStripButton());
			this->Encrypt = (gcnew System::Windows::Forms::Button());
			this->panel3 = (gcnew System::Windows::Forms::Panel());
			this->Descrypt = (gcnew System::Windows::Forms::Button());
			this->SaveBut = (gcnew System::Windows::Forms::Button());
			this->DecryptedFileName = (gcnew System::Windows::Forms::Label());
			this->panel1 = (gcnew System::Windows::Forms::Panel());
			this->Abort = (gcnew System::Windows::Forms::Button());
			this->LabProgr = (gcnew System::Windows::Forms::ProgressBar());
			this->PicBoxPanel = (gcnew System::Windows::Forms::Panel());
			this->PicBox = (gcnew System::Windows::Forms::PictureBox());
			this->ImageVolume = (gcnew System::Windows::Forms::Label());
			this->ImageSize = (gcnew System::Windows::Forms::Label());
			this->MaxCryptSize = (gcnew System::Windows::Forms::Label());
			this->openBMP = (gcnew System::Windows::Forms::OpenFileDialog());
			this->OpenFile = (gcnew System::Windows::Forms::OpenFileDialog());
			this->SaveBMP = (gcnew System::Windows::Forms::SaveFileDialog());
			this->SaveFile = (gcnew System::Windows::Forms::SaveFileDialog());
			this->SetFont = (gcnew System::Windows::Forms::FontDialog());
			this->SaveKey = (gcnew System::Windows::Forms::SaveFileDialog());
			this->OpenKey = (gcnew System::Windows::Forms::OpenFileDialog());
			this->panel2->SuspendLayout();
			this->EncryptFileToolStrip->SuspendLayout();
			this->panel3->SuspendLayout();
			this->panel1->SuspendLayout();
			this->PicBoxPanel->SuspendLayout();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->PicBox))->BeginInit();
			this->SuspendLayout();
			// 
			// panel2
			// 
			this->panel2->Controls->Add(this->BitStep);
			this->panel2->Controls->Add(this->FileName);
			this->panel2->Controls->Add(this->label);
			this->panel2->Controls->Add(this->EncryptFileToolStrip);
			this->panel2->Controls->Add(this->Encrypt);
			this->panel2->Location = System::Drawing::Point(3, 3);
			this->panel2->Name = L"panel2";
			this->panel2->Size = System::Drawing::Size(212, 220);
			this->panel2->TabIndex = 0;
			// 
			// BitStep
			// 
			this->BitStep->BackColor = System::Drawing::Color::Silver;
			this->BitStep->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			this->BitStep->Location = System::Drawing::Point(170, 146);
			this->BitStep->Name = L"BitStep";
			this->BitStep->Size = System::Drawing::Size(42, 20);
			this->BitStep->TabIndex = 3;
			this->BitStep->KeyPress += gcnew System::Windows::Forms::KeyPressEventHandler(this, &MyForm::BitStep_KeyPress);
			this->BitStep->KeyUp += gcnew System::Windows::Forms::KeyEventHandler(this, &MyForm::BitStep_KeyUp);
			// 
			// FileName
			// 
			this->FileName->AutoSize = true;
			this->FileName->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(50)), static_cast<System::Int32>(static_cast<System::Byte>(50)),
				static_cast<System::Int32>(static_cast<System::Byte>(52)));
			this->FileName->Font = (gcnew System::Drawing::Font(L"Arial", 9.75F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(204)));
			this->FileName->ForeColor = System::Drawing::Color::AntiqueWhite;
			this->FileName->Location = System::Drawing::Point(3, 32);
			this->FileName->MaximumSize = System::Drawing::Size(205, 107);
			this->FileName->MinimumSize = System::Drawing::Size(205, 0);
			this->FileName->Name = L"FileName";
			this->FileName->Size = System::Drawing::Size(205, 16);
			this->FileName->TabIndex = 2;
			this->FileName->Text = L"label1";
			this->FileName->TextAlign = System::Drawing::ContentAlignment::MiddleCenter;
			// 
			// label
			// 
			this->label->AutoSize = true;
			this->label->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(50)), static_cast<System::Int32>(static_cast<System::Byte>(50)),
				static_cast<System::Int32>(static_cast<System::Byte>(52)));
			this->label->Font = (gcnew System::Drawing::Font(L"Calibri", 9.75F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(204)));
			this->label->ForeColor = System::Drawing::Color::AntiqueWhite;
			this->label->Location = System::Drawing::Point(9, 146);
			this->label->MaximumSize = System::Drawing::Size(250, 51);
			this->label->MinimumSize = System::Drawing::Size(50, 15);
			this->label->Name = L"label";
			this->label->Size = System::Drawing::Size(114, 15);
			this->label->TabIndex = 5;
			this->label->Text = L"Шаг записи битов: ";
			// 
			// EncryptFileToolStrip
			// 
			this->EncryptFileToolStrip->BackColor = System::Drawing::Color::Gray;
			this->EncryptFileToolStrip->BackgroundImageLayout = System::Windows::Forms::ImageLayout::Stretch;
			this->EncryptFileToolStrip->GripStyle = System::Windows::Forms::ToolStripGripStyle::Hidden;
			this->EncryptFileToolStrip->Items->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(10) {
				this->toolStripButton1,
					this->открытьToolStripButton, this->toolStripSeparator1, this->сохранитьToolStripButton, this->toolStripButton2, this->toolStripSeparator2,
					this->toolStripButton3, this->toolStripButton4, this->toolStripSeparator3, this->toolStripButton5
			});
			this->EncryptFileToolStrip->LayoutStyle = System::Windows::Forms::ToolStripLayoutStyle::Flow;
			this->EncryptFileToolStrip->Location = System::Drawing::Point(0, 0);
			this->EncryptFileToolStrip->Name = L"EncryptFileToolStrip";
			this->EncryptFileToolStrip->RenderMode = System::Windows::Forms::ToolStripRenderMode::System;
			this->EncryptFileToolStrip->Size = System::Drawing::Size(212, 23);
			this->EncryptFileToolStrip->TabIndex = 1;
			this->EncryptFileToolStrip->TabStop = true;
			this->EncryptFileToolStrip->Text = L"toolStrip1";
			// 
			// toolStripButton1
			// 
			this->toolStripButton1->DisplayStyle = System::Windows::Forms::ToolStripItemDisplayStyle::Image;
			this->toolStripButton1->Image = (cli::safe_cast<System::Drawing::Image^>(resources->GetObject(L"toolStripButton1.Image")));
			this->toolStripButton1->ImageTransparentColor = System::Drawing::Color::Magenta;
			this->toolStripButton1->Name = L"toolStripButton1";
			this->toolStripButton1->Size = System::Drawing::Size(23, 20);
			this->toolStripButton1->Text = L"Открыть &изображение";
			this->toolStripButton1->Click += gcnew System::EventHandler(this, &MyForm::toolStripButton1_Click);
			// 
			// открытьToolStripButton
			// 
			this->открытьToolStripButton->DisplayStyle = System::Windows::Forms::ToolStripItemDisplayStyle::Image;
			this->открытьToolStripButton->Image = (cli::safe_cast<System::Drawing::Image^>(resources->GetObject(L"открытьToolStripButton.Image")));
			this->открытьToolStripButton->ImageTransparentColor = System::Drawing::Color::Magenta;
			this->открытьToolStripButton->Name = L"открытьToolStripButton";
			this->открытьToolStripButton->Size = System::Drawing::Size(23, 20);
			this->открытьToolStripButton->Text = L"Открыть &файл";
			this->открытьToolStripButton->Click += gcnew System::EventHandler(this, &MyForm::открытьToolStripButton_Click);
			// 
			// toolStripSeparator1
			// 
			this->toolStripSeparator1->Name = L"toolStripSeparator1";
			this->toolStripSeparator1->Size = System::Drawing::Size(6, 23);
			// 
			// сохранитьToolStripButton
			// 
			this->сохранитьToolStripButton->DisplayStyle = System::Windows::Forms::ToolStripItemDisplayStyle::Image;
			this->сохранитьToolStripButton->Image = (cli::safe_cast<System::Drawing::Image^>(resources->GetObject(L"сохранитьToolStripButton.Image")));
			this->сохранитьToolStripButton->ImageTransparentColor = System::Drawing::Color::Magenta;
			this->сохранитьToolStripButton->Name = L"сохранитьToolStripButton";
			this->сохранитьToolStripButton->Size = System::Drawing::Size(23, 20);
			this->сохранитьToolStripButton->Text = L"Сохранить &изображение";
			this->сохранитьToolStripButton->Click += gcnew System::EventHandler(this, &MyForm::сохранитьToolStripButton_Click);
			// 
			// toolStripButton2
			// 
			this->toolStripButton2->DisplayStyle = System::Windows::Forms::ToolStripItemDisplayStyle::Image;
			this->toolStripButton2->Image = (cli::safe_cast<System::Drawing::Image^>(resources->GetObject(L"toolStripButton2.Image")));
			this->toolStripButton2->ImageTransparentColor = System::Drawing::Color::Magenta;
			this->toolStripButton2->Name = L"toolStripButton2";
			this->toolStripButton2->Size = System::Drawing::Size(23, 20);
			this->toolStripButton2->Text = L"Сохранить &изображение как";
			this->toolStripButton2->Click += gcnew System::EventHandler(this, &MyForm::toolStripButton2_Click);
			// 
			// toolStripSeparator2
			// 
			this->toolStripSeparator2->Name = L"toolStripSeparator2";
			this->toolStripSeparator2->Size = System::Drawing::Size(6, 23);
			// 
			// toolStripButton3
			// 
			this->toolStripButton3->DisplayStyle = System::Windows::Forms::ToolStripItemDisplayStyle::Image;
			this->toolStripButton3->Image = (cli::safe_cast<System::Drawing::Image^>(resources->GetObject(L"toolStripButton3.Image")));
			this->toolStripButton3->ImageTransparentColor = System::Drawing::Color::Magenta;
			this->toolStripButton3->Name = L"toolStripButton3";
			this->toolStripButton3->Size = System::Drawing::Size(23, 20);
			this->toolStripButton3->Text = L"Закрыть &изображение";
			this->toolStripButton3->Click += gcnew System::EventHandler(this, &MyForm::toolStripButton3_Click);
			// 
			// toolStripButton4
			// 
			this->toolStripButton4->DisplayStyle = System::Windows::Forms::ToolStripItemDisplayStyle::Image;
			this->toolStripButton4->Image = (cli::safe_cast<System::Drawing::Image^>(resources->GetObject(L"toolStripButton4.Image")));
			this->toolStripButton4->ImageTransparentColor = System::Drawing::Color::Magenta;
			this->toolStripButton4->Name = L"toolStripButton4";
			this->toolStripButton4->Size = System::Drawing::Size(23, 20);
			this->toolStripButton4->Text = L"Закрыть &файл";
			this->toolStripButton4->Click += gcnew System::EventHandler(this, &MyForm::toolStripButton4_Click);
			// 
			// toolStripSeparator3
			// 
			this->toolStripSeparator3->Name = L"toolStripSeparator3";
			this->toolStripSeparator3->Size = System::Drawing::Size(6, 23);
			// 
			// toolStripButton5
			// 
			this->toolStripButton5->DisplayStyle = System::Windows::Forms::ToolStripItemDisplayStyle::Image;
			this->toolStripButton5->Image = (cli::safe_cast<System::Drawing::Image^>(resources->GetObject(L"toolStripButton5.Image")));
			this->toolStripButton5->ImageTransparentColor = System::Drawing::Color::Magenta;
			this->toolStripButton5->Name = L"toolStripButton5";
			this->toolStripButton5->Size = System::Drawing::Size(23, 20);
			this->toolStripButton5->Text = L"Выбрать шрифт";
			this->toolStripButton5->Click += gcnew System::EventHandler(this, &MyForm::toolStripButton5_Click);
			// 
			// Encrypt
			// 
			this->Encrypt->FlatStyle = System::Windows::Forms::FlatStyle::System;
			this->Encrypt->Font = (gcnew System::Drawing::Font(L"Calibri", 9.75F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(204)));
			this->Encrypt->Location = System::Drawing::Point(28, 185);
			this->Encrypt->Name = L"Encrypt";
			this->Encrypt->Size = System::Drawing::Size(158, 24);
			this->Encrypt->TabIndex = 0;
			this->Encrypt->Text = L"Зашифровать";
			this->Encrypt->UseVisualStyleBackColor = true;
			this->Encrypt->MouseDown += gcnew System::Windows::Forms::MouseEventHandler(this, &MyForm::Encrypt_MouseDown);
			// 
			// panel3
			// 
			this->panel3->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			this->panel3->Controls->Add(this->Descrypt);
			this->panel3->Controls->Add(this->SaveBut);
			this->panel3->Controls->Add(this->DecryptedFileName);
			this->panel3->Location = System::Drawing::Point(3, 223);
			this->panel3->Name = L"panel3";
			this->panel3->Size = System::Drawing::Size(212, 222);
			this->panel3->TabIndex = 1;
			// 
			// Descrypt
			// 
			this->Descrypt->FlatStyle = System::Windows::Forms::FlatStyle::System;
			this->Descrypt->Font = (gcnew System::Drawing::Font(L"Calibri", 9.75F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(204)));
			this->Descrypt->Location = System::Drawing::Point(27, 190);
			this->Descrypt->Name = L"Descrypt";
			this->Descrypt->Size = System::Drawing::Size(158, 24);
			this->Descrypt->TabIndex = 2;
			this->Descrypt->Text = L"Извлечь";
			this->Descrypt->UseVisualStyleBackColor = true;
			this->Descrypt->Click += gcnew System::EventHandler(this, &MyForm::Descrypt_Click);
			// 
			// SaveBut
			// 
			this->SaveBut->FlatStyle = System::Windows::Forms::FlatStyle::System;
			this->SaveBut->Font = (gcnew System::Drawing::Font(L"Calibri", 9.75F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(204)));
			this->SaveBut->Location = System::Drawing::Point(27, 160);
			this->SaveBut->Name = L"SaveBut";
			this->SaveBut->Size = System::Drawing::Size(158, 24);
			this->SaveBut->TabIndex = 1;
			this->SaveBut->Text = L"Сохранить";
			this->SaveBut->UseVisualStyleBackColor = true;
			this->SaveBut->Click += gcnew System::EventHandler(this, &MyForm::SaveBut_Click);
			// 
			// DecryptedFileName
			// 
			this->DecryptedFileName->AutoSize = true;
			this->DecryptedFileName->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(50)),
				static_cast<System::Int32>(static_cast<System::Byte>(50)), static_cast<System::Int32>(static_cast<System::Byte>(52)));
			this->DecryptedFileName->Font = (gcnew System::Drawing::Font(L"Arial", 9.75F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(204)));
			this->DecryptedFileName->ForeColor = System::Drawing::Color::AntiqueWhite;
			this->DecryptedFileName->Location = System::Drawing::Point(2, 11);
			this->DecryptedFileName->MaximumSize = System::Drawing::Size(205, 140);
			this->DecryptedFileName->MinimumSize = System::Drawing::Size(205, 0);
			this->DecryptedFileName->Name = L"DecryptedFileName";
			this->DecryptedFileName->Size = System::Drawing::Size(205, 16);
			this->DecryptedFileName->TabIndex = 0;
			this->DecryptedFileName->Text = L"label1";
			this->DecryptedFileName->TextAlign = System::Drawing::ContentAlignment::MiddleCenter;
			// 
			// panel1
			// 
			this->panel1->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			this->panel1->Controls->Add(this->Abort);
			this->panel1->Controls->Add(this->LabProgr);
			this->panel1->Controls->Add(this->PicBoxPanel);
			this->panel1->Controls->Add(this->ImageVolume);
			this->panel1->Controls->Add(this->ImageSize);
			this->panel1->Controls->Add(this->MaxCryptSize);
			this->panel1->Location = System::Drawing::Point(218, 3);
			this->panel1->Name = L"panel1";
			this->panel1->Size = System::Drawing::Size(672, 440);
			this->panel1->TabIndex = 2;
			// 
			// Abort
			// 
			this->Abort->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right));
			this->Abort->FlatStyle = System::Windows::Forms::FlatStyle::System;
			this->Abort->Location = System::Drawing::Point(298, 412);
			this->Abort->Name = L"Abort";
			this->Abort->Size = System::Drawing::Size(75, 23);
			this->Abort->TabIndex = 6;
			this->Abort->Text = L"Отмена";
			this->Abort->UseVisualStyleBackColor = true;
			this->Abort->Click += gcnew System::EventHandler(this, &MyForm::Abort_Click);
			// 
			// LabProgr
			// 
			this->LabProgr->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right));
			this->LabProgr->Enabled = false;
			this->LabProgr->Location = System::Drawing::Point(379, 412);
			this->LabProgr->Name = L"LabProgr";
			this->LabProgr->Size = System::Drawing::Size(288, 23);
			this->LabProgr->Style = System::Windows::Forms::ProgressBarStyle::Continuous;
			this->LabProgr->TabIndex = 5;
			// 
			// PicBoxPanel
			// 
			this->PicBoxPanel->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(28)), static_cast<System::Int32>(static_cast<System::Byte>(28)),
				static_cast<System::Int32>(static_cast<System::Byte>(28)));
			this->PicBoxPanel->Controls->Add(this->PicBox);
			this->PicBoxPanel->Location = System::Drawing::Point(3, 3);
			this->PicBoxPanel->Name = L"PicBoxPanel";
			this->PicBoxPanel->Size = System::Drawing::Size(658, 364);
			this->PicBoxPanel->TabIndex = 4;
			// 
			// PicBox
			// 
			this->PicBox->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(33)), static_cast<System::Int32>(static_cast<System::Byte>(33)),
				static_cast<System::Int32>(static_cast<System::Byte>(33)));
			this->PicBox->Location = System::Drawing::Point(2, -4);
			this->PicBox->Name = L"PicBox";
			this->PicBox->Size = System::Drawing::Size(658, 365);
			this->PicBox->TabIndex = 0;
			this->PicBox->TabStop = false;
			// 
			// ImageVolume
			// 
			this->ImageVolume->AutoSize = true;
			this->ImageVolume->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(50)), static_cast<System::Int32>(static_cast<System::Byte>(50)),
				static_cast<System::Int32>(static_cast<System::Byte>(52)));
			this->ImageVolume->BorderStyle = System::Windows::Forms::BorderStyle::Fixed3D;
			this->ImageVolume->Font = (gcnew System::Drawing::Font(L"Arial", 9.75F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(204)));
			this->ImageVolume->ForeColor = System::Drawing::Color::AntiqueWhite;
			this->ImageVolume->Location = System::Drawing::Point(373, 384);
			this->ImageVolume->MaximumSize = System::Drawing::Size(140, 50);
			this->ImageVolume->MinimumSize = System::Drawing::Size(50, 15);
			this->ImageVolume->Name = L"ImageVolume";
			this->ImageVolume->Size = System::Drawing::Size(50, 18);
			this->ImageVolume->TabIndex = 3;
			this->ImageVolume->Text = L"label1";
			// 
			// ImageSize
			// 
			this->ImageSize->AutoSize = true;
			this->ImageSize->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(50)), static_cast<System::Int32>(static_cast<System::Byte>(50)),
				static_cast<System::Int32>(static_cast<System::Byte>(52)));
			this->ImageSize->BorderStyle = System::Windows::Forms::BorderStyle::Fixed3D;
			this->ImageSize->Font = (gcnew System::Drawing::Font(L"Arial", 9.75F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(204)));
			this->ImageSize->ForeColor = System::Drawing::Color::AntiqueWhite;
			this->ImageSize->Location = System::Drawing::Point(248, 384);
			this->ImageSize->MaximumSize = System::Drawing::Size(100, 50);
			this->ImageSize->Name = L"ImageSize";
			this->ImageSize->Size = System::Drawing::Size(44, 18);
			this->ImageSize->TabIndex = 2;
			this->ImageSize->Text = L"label1";
			// 
			// MaxCryptSize
			// 
			this->MaxCryptSize->AutoSize = true;
			this->MaxCryptSize->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(50)), static_cast<System::Int32>(static_cast<System::Byte>(50)),
				static_cast<System::Int32>(static_cast<System::Byte>(52)));
			this->MaxCryptSize->BorderStyle = System::Windows::Forms::BorderStyle::Fixed3D;
			this->MaxCryptSize->Font = (gcnew System::Drawing::Font(L"Arial", 9.75F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(204)));
			this->MaxCryptSize->ForeColor = System::Drawing::Color::AntiqueWhite;
			this->MaxCryptSize->Location = System::Drawing::Point(2, 370);
			this->MaxCryptSize->MaximumSize = System::Drawing::Size(280, 70);
			this->MaxCryptSize->MinimumSize = System::Drawing::Size(50, 15);
			this->MaxCryptSize->Name = L"MaxCryptSize";
			this->MaxCryptSize->Size = System::Drawing::Size(50, 18);
			this->MaxCryptSize->TabIndex = 1;
			this->MaxCryptSize->Text = L"label1";
			// 
			// openBMP
			// 
			this->openBMP->FileName = L"openBMP";
			// 
			// OpenFile
			// 
			this->OpenFile->FileName = L"openFileDialog1";
			// 
			// OpenKey
			// 
			this->OpenKey->FileName = L"openFileDialog1";
			// 
			// MyForm
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(6, 13);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(50)), static_cast<System::Int32>(static_cast<System::Byte>(50)),
				static_cast<System::Int32>(static_cast<System::Byte>(52)));
			this->BackgroundImageLayout = System::Windows::Forms::ImageLayout::Zoom;
			this->ClientSize = System::Drawing::Size(894, 448);
			this->Controls->Add(this->panel1);
			this->Controls->Add(this->panel3);
			this->Controls->Add(this->panel2);
			this->MinimumSize = System::Drawing::Size(790, 487);
			this->Name = L"MyForm";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterScreen;
			this->Text = L"Stegan";
			this->FormClosed += gcnew System::Windows::Forms::FormClosedEventHandler(this, &MyForm::MyForm_FormClosed);
			this->Load += gcnew System::EventHandler(this, &MyForm::MyForm_Load);
			this->Resize += gcnew System::EventHandler(this, &MyForm::MyForm_Resize);
			this->panel2->ResumeLayout(false);
			this->panel2->PerformLayout();
			this->EncryptFileToolStrip->ResumeLayout(false);
			this->EncryptFileToolStrip->PerformLayout();
			this->panel3->ResumeLayout(false);
			this->panel3->PerformLayout();
			this->panel1->ResumeLayout(false);
			this->panel1->PerformLayout();
			this->PicBoxPanel->ResumeLayout(false);
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->PicBox))->EndInit();
			this->ResumeLayout(false);

		}
#pragma endregion
	private: System::Void MyForm_Load(System::Object^ sender, System::EventArgs^ e);
	private: System::Void Encrypt_MouseDown(System::Object^ sender, System::Windows::Forms::MouseEventArgs^ e);
	private: System::Void Descrypt_Click(System::Object^ sender, System::EventArgs^ e);
	private: System::Void SaveBut_Click(System::Object^ sender, System::EventArgs^ e);
	private: System::Void MyForm_FormClosed(System::Object^ sender, System::Windows::Forms::FormClosedEventArgs^ e);
	private: System::Void toolStripButton1_Click(System::Object^ sender, System::EventArgs^ e);
	private: System::Void открытьToolStripButton_Click(System::Object^ sender, System::EventArgs^ e);
	private: System::Void сохранитьToolStripButton_Click(System::Object^ sender, System::EventArgs^ e);
	private: System::Void toolStripButton2_Click(System::Object^ sender, System::EventArgs^ e);
	private: System::Void toolStripButton3_Click(System::Object^ sender, System::EventArgs^ e);
	private: System::Void toolStripButton4_Click(System::Object^ sender, System::EventArgs^ e);
	private: System::Void toolStripButton5_Click(System::Object^ sender, System::EventArgs^ e);
	private: System::Void MyForm_Resize(System::Object^ sender, System::EventArgs^ e);
	private: System::Void BitStep_KeyPress(System::Object^ sender, System::Windows::Forms::KeyPressEventArgs^ e);
	private: System::Void BitStep_KeyUp(System::Object^ sender, System::Windows::Forms::KeyEventArgs^ e);
	private: System::Void Abort_Click(System::Object^ sender, System::EventArgs^ e);
};

	

}
