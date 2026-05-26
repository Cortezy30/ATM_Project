#pragma once

#include "ATM.h"
#include "ATMClient.h"
namespace Problem1ATM {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;


	public ref class MyForm : public System::Windows::Forms::Form {
	private:
		ATM^ atm;
	private: System::Windows::Forms::Panel^ Loginpanel;

	private: System::Windows::Forms::Button^ btnLogin;
	private: System::Windows::Forms::TextBox^ txtPassword;
	private: System::Windows::Forms::Label^ password_Label;
	private: System::Windows::Forms::TextBox^ txtUsername;
	private: System::Windows::Forms::Label^ username_Label;
		   ATMClient^ atmclient;
	public:
		MyForm(void) {
			InitializeComponent();
			atm = gcnew ATM();
			atmclient = gcnew ATMClient();
			UpdateUI();
		}

	protected:
		~MyForm() {
			if (components) {
				delete components;
			}
		}
	private: System::Windows::Forms::TextBox^ txtNumber;
	protected:

	private:
		

	private: System::Windows::Forms::Button^ btn1;
	private: System::Windows::Forms::Button^ btn2;
	private: System::Windows::Forms::Button^ btn3;
	private: System::Windows::Forms::Button^ btn4;
	private: System::Windows::Forms::Button^ btn5;
	private: System::Windows::Forms::Button^ btn6;
	private: System::Windows::Forms::Button^ btn7;
	private: System::Windows::Forms::Button^ btn8;
	private: System::Windows::Forms::Button^ btn9;
	private: System::Windows::Forms::Label^ txtDisplay;
	private: System::Windows::Forms::Button^ btn0;
	private: System::Windows::Forms::Button^ btnDot;
	private: System::Windows::Forms::Button^ btnCE;
	private: System::Windows::Forms::Button^ btnA;
	private: System::Windows::Forms::Button^ btnB;
	private: System::Windows::Forms::Button^ btnC;











		System::ComponentModel::Container^ components;

#pragma region Windows Form Designer generated code
		void InitializeComponent(void) {
			this->txtNumber = (gcnew System::Windows::Forms::TextBox());
			this->btn1 = (gcnew System::Windows::Forms::Button());
			this->btn2 = (gcnew System::Windows::Forms::Button());
			this->btn3 = (gcnew System::Windows::Forms::Button());
			this->btn4 = (gcnew System::Windows::Forms::Button());
			this->btn5 = (gcnew System::Windows::Forms::Button());
			this->btn6 = (gcnew System::Windows::Forms::Button());
			this->btn7 = (gcnew System::Windows::Forms::Button());
			this->btn8 = (gcnew System::Windows::Forms::Button());
			this->btn9 = (gcnew System::Windows::Forms::Button());
			this->txtDisplay = (gcnew System::Windows::Forms::Label());
			this->btn0 = (gcnew System::Windows::Forms::Button());
			this->btnDot = (gcnew System::Windows::Forms::Button());
			this->btnCE = (gcnew System::Windows::Forms::Button());
			this->btnA = (gcnew System::Windows::Forms::Button());
			this->btnB = (gcnew System::Windows::Forms::Button());
			this->btnC = (gcnew System::Windows::Forms::Button());
			this->Loginpanel = (gcnew System::Windows::Forms::Panel());
			this->btnLogin = (gcnew System::Windows::Forms::Button());
			this->txtPassword = (gcnew System::Windows::Forms::TextBox());
			this->password_Label = (gcnew System::Windows::Forms::Label());
			this->txtUsername = (gcnew System::Windows::Forms::TextBox());
			this->username_Label = (gcnew System::Windows::Forms::Label());
			this->Loginpanel->SuspendLayout();
			this->SuspendLayout();
			// 
			// txtNumber
			// 
			this->txtNumber->Location = System::Drawing::Point(78, 12);
			this->txtNumber->Name = L"txtNumber";
			this->txtNumber->Size = System::Drawing::Size(120, 22);
			this->txtNumber->TabIndex = 0;
			// 
			// btn1
			// 
			this->btn1->Location = System::Drawing::Point(78, 34);
			this->btn1->Name = L"btn1";
			this->btn1->Size = System::Drawing::Size(40, 25);
			this->btn1->TabIndex = 1;
			this->btn1->Text = L"1";
			this->btn1->UseVisualStyleBackColor = true;
			this->btn1->Click += gcnew System::EventHandler(this, &MyForm::btnNumber_Click);
			// 
			// btn2
			// 
			this->btn2->Location = System::Drawing::Point(118, 34);
			this->btn2->Name = L"btn2";
			this->btn2->Size = System::Drawing::Size(40, 25);
			this->btn2->TabIndex = 2;
			this->btn2->Text = L"2";
			this->btn2->UseVisualStyleBackColor = true;
			this->btn2->Click += gcnew System::EventHandler(this, &MyForm::btnNumber_Click);
			// 
			// btn3
			// 
			this->btn3->Location = System::Drawing::Point(158, 34);
			this->btn3->Name = L"btn3";
			this->btn3->Size = System::Drawing::Size(40, 25);
			this->btn3->TabIndex = 3;
			this->btn3->Text = L"3";
			this->btn3->UseVisualStyleBackColor = true;
			this->btn3->Click += gcnew System::EventHandler(this, &MyForm::btnNumber_Click);
			// 
			// btn4
			// 
			this->btn4->Location = System::Drawing::Point(78, 56);
			this->btn4->Name = L"btn4";
			this->btn4->Size = System::Drawing::Size(40, 25);
			this->btn4->TabIndex = 4;
			this->btn4->Text = L"4";
			this->btn4->UseVisualStyleBackColor = true;
			this->btn4->Click += gcnew System::EventHandler(this, &MyForm::btnNumber_Click);
			// 
			// btn5
			// 
			this->btn5->Location = System::Drawing::Point(118, 56);
			this->btn5->Name = L"btn5";
			this->btn5->Size = System::Drawing::Size(40, 25);
			this->btn5->TabIndex = 5;
			this->btn5->Text = L"5";
			this->btn5->UseVisualStyleBackColor = true;
			this->btn5->Click += gcnew System::EventHandler(this, &MyForm::btnNumber_Click);
			// 
			// btn6
			// 
			this->btn6->Location = System::Drawing::Point(158, 56);
			this->btn6->Name = L"btn6";
			this->btn6->Size = System::Drawing::Size(40, 25);
			this->btn6->TabIndex = 6;
			this->btn6->Text = L"6";
			this->btn6->UseVisualStyleBackColor = true;
			this->btn6->Click += gcnew System::EventHandler(this, &MyForm::btnNumber_Click);
			// 
			// btn7
			// 
			this->btn7->Location = System::Drawing::Point(78, 78);
			this->btn7->Name = L"btn7";
			this->btn7->Size = System::Drawing::Size(40, 25);
			this->btn7->TabIndex = 7;
			this->btn7->Text = L"7";
			this->btn7->UseVisualStyleBackColor = true;
			this->btn7->Click += gcnew System::EventHandler(this, &MyForm::btnNumber_Click);
			// 
			// btn8
			// 
			this->btn8->Location = System::Drawing::Point(118, 78);
			this->btn8->Name = L"btn8";
			this->btn8->Size = System::Drawing::Size(40, 25);
			this->btn8->TabIndex = 8;
			this->btn8->Text = L"8";
			this->btn8->UseVisualStyleBackColor = true;
			this->btn8->Click += gcnew System::EventHandler(this, &MyForm::btnNumber_Click);
			// 
			// btn9
			// 
			this->btn9->Location = System::Drawing::Point(158, 78);
			this->btn9->Name = L"btn9";
			this->btn9->Size = System::Drawing::Size(40, 25);
			this->btn9->TabIndex = 9;
			this->btn9->Text = L"9";
			this->btn9->UseVisualStyleBackColor = true;
			this->btn9->Click += gcnew System::EventHandler(this, &MyForm::btnNumber_Click);
			// 
			// txtDisplay
			// 
			this->txtDisplay->BorderStyle = System::Windows::Forms::BorderStyle::Fixed3D;
			this->txtDisplay->Location = System::Drawing::Point(44, 136);
			this->txtDisplay->Name = L"txtDisplay";
			this->txtDisplay->Size = System::Drawing::Size(183, 46);
			this->txtDisplay->TabIndex = 10;
			// 
			// btn0
			// 
			this->btn0->Location = System::Drawing::Point(78, 105);
			this->btn0->Name = L"btn0";
			this->btn0->Size = System::Drawing::Size(40, 25);
			this->btn0->TabIndex = 11;
			this->btn0->Text = L"0";
			this->btn0->UseVisualStyleBackColor = true;
			this->btn0->Click += gcnew System::EventHandler(this, &MyForm::btnNumber_Click);
			// 
			// btnDot
			// 
			this->btnDot->Location = System::Drawing::Point(118, 105);
			this->btnDot->Name = L"btnDot";
			this->btnDot->Size = System::Drawing::Size(40, 25);
			this->btnDot->TabIndex = 12;
			this->btnDot->Text = L".";
			this->btnDot->UseVisualStyleBackColor = true;
			this->btnDot->Click += gcnew System::EventHandler(this, &MyForm::btnDot_Click);
			// 
			// btnCE
			// 
			this->btnCE->Location = System::Drawing::Point(158, 105);
			this->btnCE->Name = L"btnCE";
			this->btnCE->Size = System::Drawing::Size(40, 25);
			this->btnCE->TabIndex = 13;
			this->btnCE->Text = L"CE";
			this->btnCE->UseVisualStyleBackColor = true;
			this->btnCE->Click += gcnew System::EventHandler(this, &MyForm::btnCE_Click);
			// 
			// btnA
			// 
			this->btnA->Location = System::Drawing::Point(108, 185);
			this->btnA->Name = L"btnA";
			this->btnA->Size = System::Drawing::Size(50, 30);
			this->btnA->TabIndex = 14;
			this->btnA->UseVisualStyleBackColor = true;
			this->btnA->Click += gcnew System::EventHandler(this, &MyForm::btnA_Click_Transaction);
			// 
			// btnB
			// 
			this->btnB->Location = System::Drawing::Point(108, 221);
			this->btnB->Name = L"btnB";
			this->btnB->Size = System::Drawing::Size(50, 30);
			this->btnB->TabIndex = 15;
			this->btnB->UseVisualStyleBackColor = true;
			this->btnB->Click += gcnew System::EventHandler(this, &MyForm::btnB_Click_Transaction);
			// 
			// btnC
			// 
			this->btnC->Location = System::Drawing::Point(108, 257);
			this->btnC->Name = L"btnC";
			this->btnC->Size = System::Drawing::Size(50, 30);
			this->btnC->TabIndex = 16;
			this->btnC->UseVisualStyleBackColor = true;
			this->btnC->Click += gcnew System::EventHandler(this, &MyForm::btnC_Click);
			// 
			// Loginpanel
			// 
			this->Loginpanel->BorderStyle = System::Windows::Forms::BorderStyle::Fixed3D;
			this->Loginpanel->Controls->Add(this->btnLogin);
			this->Loginpanel->Controls->Add(this->txtPassword);
			this->Loginpanel->Controls->Add(this->password_Label);
			this->Loginpanel->Controls->Add(this->txtUsername);
			this->Loginpanel->Controls->Add(this->username_Label);
			this->Loginpanel->Dock = System::Windows::Forms::DockStyle::Fill;
			this->Loginpanel->Location = System::Drawing::Point(0, 0);
			this->Loginpanel->Name = L"Loginpanel";
			this->Loginpanel->Size = System::Drawing::Size(290, 561);
			this->Loginpanel->TabIndex = 17;
			// 
			// btnLogin
			// 
			this->btnLogin->Location = System::Drawing::Point(106, 190);
			this->btnLogin->Name = L"btnLogin";
			this->btnLogin->Size = System::Drawing::Size(70, 30);
			this->btnLogin->TabIndex = 4;
			this->btnLogin->Text = L"Login";
			this->btnLogin->UseVisualStyleBackColor = true;
			this->btnLogin->Click += gcnew System::EventHandler(this, &MyForm::btnLogin_Click);
			// 
			// txtPassword
			// 
			this->txtPassword->Location = System::Drawing::Point(74, 148);
			this->txtPassword->Name = L"txtPassword";
			this->txtPassword->Size = System::Drawing::Size(129, 22);
			this->txtPassword->TabIndex = 3;
			this->txtPassword->UseSystemPasswordChar = true;
			// 
			// password_Label
			// 
			this->password_Label->AutoSize = true;
			this->password_Label->Location = System::Drawing::Point(107, 116);
			this->password_Label->Name = L"password_Label";
			this->password_Label->Size = System::Drawing::Size(69, 17);
			this->password_Label->TabIndex = 2;
			this->password_Label->Text = L"Password";
			// 
			// txtUsername
			// 
			this->txtUsername->Location = System::Drawing::Point(74, 82);
			this->txtUsername->Name = L"txtUsername";
			this->txtUsername->Size = System::Drawing::Size(133, 22);
			this->txtUsername->TabIndex = 1;
			// 
			// username_Label
			// 
			this->username_Label->AutoSize = true;
			this->username_Label->Location = System::Drawing::Point(103, 62);
			this->username_Label->Name = L"username_Label";
			this->username_Label->Size = System::Drawing::Size(73, 17);
			this->username_Label->TabIndex = 0;
			this->username_Label->Text = L"Username";
			// 
			// MyForm
			// 
			this->ClientSize = System::Drawing::Size(290, 561);
			this->Controls->Add(this->Loginpanel);
			this->Controls->Add(this->btnC);
			this->Controls->Add(this->btnB);
			this->Controls->Add(this->btnA);
			this->Controls->Add(this->btnCE);
			this->Controls->Add(this->btnDot);
			this->Controls->Add(this->btn0);
			this->Controls->Add(this->txtDisplay);
			this->Controls->Add(this->btn9);
			this->Controls->Add(this->btn8);
			this->Controls->Add(this->btn7);
			this->Controls->Add(this->btn6);
			this->Controls->Add(this->btn5);
			this->Controls->Add(this->btn4);
			this->Controls->Add(this->btn3);
			this->Controls->Add(this->btn2);
			this->Controls->Add(this->btn1);
			this->Controls->Add(this->txtNumber);
			this->Name = L"MyForm";
			this->Load += gcnew System::EventHandler(this, &MyForm::MyForm_Load);
			this->Loginpanel->ResumeLayout(false);
			this->Loginpanel->PerformLayout();
			this->ResumeLayout(false);
			this->PerformLayout();

		}
#pragma endregion

	private:
		// **Updates UI elements based on ATM state**
		void UpdateUI() {
			txtDisplay->Text = GetStateMessage();
			txtNumber->Clear();

			if (atm->GetState() == State::TRANSACT) {
				// Ask the server for full balance string
				String^ balanceResponse = atmclient->SendCommand("BALANCE");

				// Extract the appropriate account balance
				AccountType accType = atm->GetSelectedAccount();
				String^ displayBalance = "";

				if (balanceResponse->StartsWith("CHECKING")) {
					// Example server response: "CHECKING: 400.0 SAVINGS: 1200.0"
					array<String^>^ parts = balanceResponse->Split(' ');
					for (int i = 0; i < parts->Length; i++) {
						if ((accType == AccountType::CHECKING && parts[i]->StartsWith("CHECKING")) ||
							(accType == AccountType::SAVINGS && parts[i]->StartsWith("SAVINGS"))) {
							displayBalance = parts[i];
							break;
						}
					}
					txtDisplay->Text += "\n" + displayBalance;
				}
				else {
					txtDisplay->Text += "\n" + balanceResponse; // Fallback: show entire message
				}
			}
				

			// Clean up all existing handlers first
			btnA->Click -= gcnew System::EventHandler(this, &MyForm::btnA_Click);
			btnA->Click -= gcnew System::EventHandler(this, &MyForm::btnA_Click_Account);
			btnA->Click -= gcnew System::EventHandler(this, &MyForm::btnA_Click_Transaction);

			btnB->Click -= gcnew System::EventHandler(this, &MyForm::btnB_Click_Account);
			btnB->Click -= gcnew System::EventHandler(this, &MyForm::btnB_Click_Transaction);

			btnC->Click -= gcnew System::EventHandler(this, &MyForm::btnC_Click_Exit);
			btnC->Click -= gcnew System::EventHandler(this, &MyForm::btnC_Click);

			// Update button labels and event handlers based on currentState
			switch (atm->GetState()) {
			case State::START:
				btnA->Text = "OK";
				btnB->Visible = false;
				btnB->Enabled = false;
				btnC->Text = "Exit";
				btnC->Enabled = true;

				btnA->Click += gcnew System::EventHandler(this, &MyForm::btnA_Click);
				btnC->Click += gcnew System::EventHandler(this, &MyForm::btnC_Click_Exit);
				break;

			case State::PIN:
				btnA->Text = "OK";
				btnB->Enabled = false;
				btnC->Text = "Cancel";
				btnC->Enabled = true;

				btnA->Click += gcnew System::EventHandler(this, &MyForm::btnA_Click);
				btnC->Click += gcnew System::EventHandler(this, &MyForm::btnC_Click);
				break;

			case State::ACCOUNT:
				btnA->Text = "Checking";
				btnB->Text = "Savings";
				btnB->Visible = true;
				btnB->Enabled = true;
				btnC->Text = "Cancel";
				btnC->Enabled = true;

				btnA->Click += gcnew System::EventHandler(this, &MyForm::btnA_Click_Account);
				btnB->Click += gcnew System::EventHandler(this, &MyForm::btnB_Click_Account);
				btnC->Click += gcnew System::EventHandler(this, &MyForm::btnC_Click);
				break;

			case State::TRANSACT:
				btnA->Text = "Withdraw";
				btnB->Text = "Deposit";
				btnA->Enabled = true;
				btnB->Enabled = true;
				btnC->Text = "Cancel";
				btnC->Enabled = true;

				btnA->Click += gcnew System::EventHandler(this, &MyForm::btnA_Click_Transaction);
				btnB->Click += gcnew System::EventHandler(this, &MyForm::btnB_Click_Transaction);
				btnC->Click += gcnew System::EventHandler(this, &MyForm::btnC_Click);
				break;
			}
		}



		// **Returns the appropriate message for the ATM state**
		String^ GetStateMessage() {
			switch (atm->GetState()) {
			case State::START: return "Enter customer number and press OK";
			case State::PIN: return "Enter PIN and press OK";
			case State::ACCOUNT: return "Select Account";
			case State::TRANSACT: return "Enter amount and select transaction";
			default: return "Unknown State";
			}
		}

		// **Handles number button clicks**
		void btnNumber_Click(System::Object^ sender, System::EventArgs^ e) {
			Button^ btn = safe_cast<Button^>(sender);
			txtNumber->Text += btn->Text;
		}

		// **Handles Clear Entry (CE) button**
		void btnCE_Click(System::Object^ sender, System::EventArgs^ e) {
			txtNumber->Clear();
		}

		// **Handles Decimal Point (.) button**
		void btnDot_Click(System::Object^ sender, System::EventArgs^ e) {
			if (!txtNumber->Text->Contains(".")) {
				txtNumber->Text += ".";
			}
		}

		// **OK button handler (Handles Start & PIN state)**
		void btnA_Click(System::Object^ sender, System::EventArgs^ e) {
			State currentState = atm->GetState();

			if (currentState == State::START) {
				// Connect to the server at localhost:5000
				if (!atmclient->IsConnected) {
					if (!atmclient->Connect("127.0.0.1", 5000)) {
						MessageBox::Show("Failed to connect to server at 127.0.0.1:5000", "Connection Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
						return;
					}
					if (!atmclient->PerformAESHandshake()) {
						MessageBox::Show("Handshake failed. Exiting.");
						atmclient->Disconnect();
						return;
					}
				}

				int customerNumber;
				if (!Int32::TryParse(txtNumber->Text, customerNumber) || customerNumber <= 0) {
					MessageBox::Show("Invalid customer number. Please enter a valid number.", "Input Error", MessageBoxButtons::OK, MessageBoxIcon::Warning);
					return;
				}

				atm->SetCustomerNumber(customerNumber);  // Proceed to PIN state
			}
			else if (currentState == State::PIN) {
				int pin;
				if (!Int32::TryParse(txtNumber->Text, pin)) {
					MessageBox::Show("Invalid PIN. Please enter digits only.", "Input Error", MessageBoxButtons::OK, MessageBoxIcon::Warning);
					return;
				}

				int custNum = atm->GetCustomerNumber();
				String^ response = atmclient->SendCommand("FIND_CUSTOMER " + custNum + " " + pin);

				if (response == "OK") {
					atm->SetState(State::ACCOUNT);
				}
				else {
					MessageBox::Show("Authentication failed: " + response, "Login Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
					atm->Reset();
				}
			}
			UpdateUI();
		}
			

		// **Account selection handlers**
		void btnA_Click_Account(System::Object^ sender, System::EventArgs^ e) {
			atm->SelectAccount(AccountType::CHECKING);  // Tracks the choice
			atm->SetState(State::TRANSACT);

			// Optional: Show current balance from server
			String^ response = atmclient->SendCommand("BALANCE");
			MessageBox::Show(response, "Current Balance", MessageBoxButtons::OK, MessageBoxIcon::Information);


			UpdateUI();
		}

		void btnB_Click_Account(System::Object^ sender, System::EventArgs^ e) {
			atm->SelectAccount(AccountType::SAVINGS);
			atm->SetState(State::TRANSACT);

			String^ response = atmclient->SendCommand("BALANCE");
			MessageBox::Show(response, "Current Balance", MessageBoxButtons::OK, MessageBoxIcon::Information);

			UpdateUI();

			
		}

		// **Transaction handlers**
		void btnA_Click_Transaction(System::Object^ sender, System::EventArgs^ e) {
			double amount;
			if (!Double::TryParse(txtNumber->Text, amount) || amount <= 0) {
				MessageBox::Show("Please enter a valid amount.", "Input Error", MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return;
			}

			String^ accType = atm->GetSelectedAccount() == AccountType::CHECKING ? "CHECKING" : "SAVINGS";
			String^ response = atmclient->SendCommand("WITHDRAW " + accType + " " + amount.ToString("F2"));

			// Show basic result first
			MessageBox::Show(response, "Withdrawal Result", MessageBoxButtons::OK, MessageBoxIcon::Information);

			// Parse balance if format is "NEW_BALANCE 123.45"
			if (response->StartsWith("NEW_BALANCE")) {
				array<String^>^ parts = response->Split(' ');
				if (parts->Length == 2) {
					double newBalance;
					if (Double::TryParse(parts[1], newBalance)) {
						if (newBalance < 0) {
							MessageBox::Show("Warning: Your account is overdrawn!", "Overdraft Alert", MessageBoxButtons::OK, MessageBoxIcon::Warning);
						}
					}
				}
			}
			UpdateUI();

		}

		void btnB_Click_Transaction(System::Object^ sender, System::EventArgs^ e) {
			double amount;
			if (!Double::TryParse(txtNumber->Text, amount) || amount <= 0) {
				MessageBox::Show("Please enter a valid amount.", "Input Error", MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return;
			}

			String^ accType = atm->GetSelectedAccount() == AccountType::CHECKING ? "CHECKING" : "SAVINGS";
			String^ response = atmclient->SendCommand("DEPOSIT " + accType + " " + amount.ToString("F2"));

			MessageBox::Show(response, "Deposit Result", MessageBoxButtons::OK, MessageBoxIcon::Information);
			UpdateUI();

		}

		// **Cancel button handler**
		void btnC_Click(System::Object^ sender, System::EventArgs^ e) {
			if (atmclient->IsConnected) {
				atmclient->SendCommand("QUIT");
				atmclient->Disconnect();
			}

			atm->Reset();
			UpdateUI();
		}

		// **Exit button handler**
		void btnC_Click_Exit(System::Object^ sender, System::EventArgs^ e) {
			Application::Exit();
		}
	private: System::Void MyForm_Load(System::Object^ sender, System::EventArgs^ e) {
			Loginpanel->Visible = true; // show login first
			UpdateUI();
	}

private: System::Void numericLossRate_ValueChanged(System::Object^ sender, System::EventArgs^ e) {
}
private: System::Void numericCorruptRate_ValueChanged(System::Object^ sender, System::EventArgs^ e) {
}
private: System::Void numericDelayRate_ValueChanged(System::Object^ sender, System::EventArgs^ e) {
}
private: System::Void btn_Apply_Click(System::Object^ sender, System::EventArgs^ e) {

}
private: System::Void btnLogin_Click(System::Object^ sender, System::EventArgs^ e) {
	String^ username = txtUsername->Text->Trim();
	String^ password = txtPassword->Text;

	if (username == "" || password == "") {
		MessageBox::Show("Please enter both username and password.", "Login Error");
		return;
	}

	// Try to connect if not already
	if (!atmclient->IsConnected) {
		if (!atmclient->Connect("127.0.0.1", 5000)) {
			MessageBox::Show("Could not connect to the server.", "Connection Error");
			return;
		}
		if (!atmclient->PerformAESHandshake()) {
			MessageBox::Show("Handshake failed. Exiting.");
			atmclient->Disconnect();
			return;
		}
	}

	String^ response = atmclient->SendCommand("LOGIN " + username + " " + password);
	if (response == "OK") {
		MessageBox::Show("Login successful.", "Welcome");

		// Hide login panel and continue to ATM workflow
		Loginpanel->Visible = false;
		atm->Reset();
		UpdateUI(); // start at START state
	}
	else {
		MessageBox::Show("Login failed. Please try again.", "Access Denied");
	}
}
};
}