#include "MyForm.h"
#include <cstdlib>

using namespace System;
using namespace System::Windows::Forms;
using namespace System::Data;
using namespace System::Drawing;
using namespace System::IO;

System::Drawing::Font^ load_font();

void save_font(FontDialog^ SetFont);

void setsizes(Size^ s , Panel^ PicPanel, Panel^ OpenFilePanel, Panel^ DescrFilePanel, Panel^ PicBoxPanel,
	Label^ ImageSize, Label^ ImageVolume, Label^ MaxCryptSize, Label^ FileName,
	Label^ DecryptedFileName, PictureBox^ PicBox, Label^ ss, TextBox^ tb, ProgressBar^ pr);