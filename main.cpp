/*
 * ============================================================================
 *  FILE: main.cpp
 *  MO TA: Chuong trinh mo phong Mach Kiem Tra Chan Le 4 Bit (IC 74180)
 *         Su dung phuong phap Lap trinh Huong Doi Tuong C++
 * ============================================================================
 *  BIEN DICH VA CHAY:
 *    Windows (CMD/PowerShell):
 *      g++ -o parity main.cpp -std=c++11
 *      parity.exe
 *
 *    Ubuntu/Linux (Terminal):
 *      g++ -o parity main.cpp -std=c++11
 *      ./parity
 * ============================================================================
 *  CAC KHAI NIEM OOP DUOC MINH HOA:
 *    1. Class              : LogicGate, BinaryGate, XorGate, ParityChecker4Bit
 *    2. Constructor/Destructor : Tat ca cac class deu co
 *    3. Inheritance         : LogicGate -> BinaryGate -> XorGate (da cap)
 *    4. Templates           : BitInput<N>, validateRange<T>()
 *    5. Exception           : GateException, InvalidInputException, PinException
 *    6. Friends             : operator<<, displayGateInfo, printCircuitDiagram
 *    7. Function Overloading: compute(bool,bool,bool,bool), compute(int),
 *                             compute(BitInput<4>), setNextPin(bool/int)
 *    8. Static Var/Function : gateCount, instanceCount, connCount
 *    9. Composite Classes   : ParityChecker4Bit chua XorGate*, BitInput<4>
 * ============================================================================
 */

#include "logic_gates.h"

/* ============================================================
 *  HAM IN HEADER VA MENU
 * ============================================================ */

void printHeader() {
    cout << endl;
    cout << "  ==========================================================" << endl;
    cout << "   CHUONG TRINH MO PHONG MACH KIEM TRA CHAN LE 4 BIT       " << endl;
    cout << "   (Even Parity Checker - Tham chieu IC 74180)             " << endl;
    cout << "   Phuong phap: Lap trinh Huong Doi Tuong C++              " << endl;
    cout << "  ==========================================================" << endl;
}

void printMenu() {
    cout << endl;
    cout << "  +--------------------------------------------------+" << endl;
    cout << "  |                   MENU CHINH                     |" << endl;
    cout << "  +--------------------------------------------------+" << endl;
    cout << "  |  1. In bang su that (Truth Table)                |" << endl;
    cout << "  |  2. Nhap gia tri ngo vao thu cong (4 bit)       |" << endl;
    cout << "  |  3. Nhap tu gia tri thap phan (0-15)            |" << endl;
    cout << "  |  4. Nhap tu BitInput<4> (Template demo)         |" << endl;
    cout << "  |  5. Hien thi so do mach                         |" << endl;
    cout << "  |  6. Thong tin he thong (OOP Info)               |" << endl;
    cout << "  |  7. Demo Connector (ket noi cong logic)         |" << endl;
    cout << "  |  0. Thoat chuong trinh                          |" << endl;
    cout << "  +--------------------------------------------------+" << endl;
    cout << "  Lua chon cua ban: ";
}

/* ============================================================
 *  CHUC NANG 2: Nhap ngo vao thu cong
 *  Minh hoa: Function Overloading compute(bool,bool,bool,bool)
 *            Exception Handling, Friends
 * ============================================================ */

void manualInput(ParityChecker4Bit& checker) {
    cout << "\n  --- Nhap gia tri ngo vao (0 hoac 1) ---" << endl;

    int a = readInt("  A = ");
    validateRange(a, 0, 1, string("A"));

    int b = readInt("  B = ");
    validateRange(b, 0, 1, string("B"));

    int c = readInt("  C = ");
    validateRange(c, 0, 1, string("C"));

    int d = readInt("  D = ");
    validateRange(d, 0, 1, string("D"));

    // FUNCTION OVERLOADING: goi compute(bool, bool, bool, bool)
    bool result = checker.compute((bool)a, (bool)b, (bool)c, (bool)d);

    string parityStr = (result == 0)
        ? "CHAN (Even Parity)" : "LE (Odd Parity)  ";

    cout << endl;
    cout << "  +========================================+" << endl;
    cout << "  |           KET QUA TINH TOAN            |" << endl;
    cout << "  +========================================+" << endl;
    cout << "  |  Ngo vao:  A=" << a << "  B=" << b
         << "  C=" << c << "  D=" << d << "              |" << endl;
    cout << "  +----------------------------------------+" << endl;
    cout << "  |  XOR1: A XOR B   = " << a << " XOR " << b
         << " = " << checker.getOut1() << "          |" << endl;
    cout << "  |  XOR2: C XOR D   = " << c << " XOR " << d
         << " = " << checker.getOut2() << "          |" << endl;
    cout << "  |  XOR3: Out1 XOR Out2 = " << checker.getOut1()
         << " XOR " << checker.getOut2() << " = " << result
         << "      |" << endl;
    cout << "  +----------------------------------------+" << endl;
    cout << "  |  >> Ngo ra: P = " << result
         << "                      |" << endl;
    cout << "  |  >> Ket qua: " << parityStr << "   |" << endl;
    cout << "  +========================================+" << endl;

    // Su dung FRIEND FUNCTION de hien thi trang thai
    printCircuitStatus(checker);
}

/* ============================================================
 *  CHUC NANG 3: Nhap tu gia tri thap phan
 *  Minh hoa: Function Overloading compute(int)
 * ============================================================ */

void decimalInput(ParityChecker4Bit& checker) {
    int decimal = readInt("\n  Nhap gia tri thap phan (0-15): ");

    // FUNCTION OVERLOADING: goi compute(int)
    bool result = checker.compute(decimal);

    bool a = (decimal >> 3) & 1;
    bool b = (decimal >> 2) & 1;
    bool c = (decimal >> 1) & 1;
    bool d =  decimal       & 1;

    string parityStr = (result == 0) ? "CHAN (Even)" : "LE (Odd)  ";

    cout << endl;
    cout << "  +========================================+" << endl;
    cout << "  |     KET QUA (Thap phan: " << setw(2) << decimal
         << ")            |" << endl;
    cout << "  +========================================+" << endl;
    cout << "  |  Nhi phan:  " << a << " " << b << " "
         << c << " " << d << "                       |" << endl;
    cout << "  |  A=" << a << "  B=" << b
         << "  C=" << c << "  D=" << d
         << "                      |" << endl;
    cout << "  |  Out1 (A XOR B) = " << checker.getOut1()
         << "                    |" << endl;
    cout << "  |  Out2 (C XOR D) = " << checker.getOut2()
         << "                    |" << endl;
    cout << "  |  P = " << result
         << "                                |" << endl;
    cout << "  |  Ket qua: " << parityStr
         << "                    |" << endl;
    cout << "  +========================================+" << endl;
}

/* ============================================================
 *  CHUC NANG 4: Nhap tu BitInput<4>
 *  Minh hoa: Template class BitInput<4>,
 *            Function Overloading compute(BitInput<4>)
 * ============================================================ */

void templateInput(ParityChecker4Bit& checker) {
    cout << "\n  --- Demo su dung Template class BitInput<4> ---" << endl;

    // Tao doi tuong TEMPLATE
    BitInput<4> bits;

    int a = readInt("  Nhap bit 0 (A) = ");
    validateRange(a, 0, 1, string("Bit 0"));
    bits.setBit(0, (bool)a);

    int b = readInt("  Nhap bit 1 (B) = ");
    validateRange(b, 0, 1, string("Bit 1"));
    bits.setBit(1, (bool)b);

    int c = readInt("  Nhap bit 2 (C) = ");
    validateRange(c, 0, 1, string("Bit 2"));
    bits.setBit(2, (bool)c);

    int d = readInt("  Nhap bit 3 (D) = ");
    validateRange(d, 0, 1, string("Bit 3"));
    bits.setBit(3, (bool)d);

    cout << "\n  BitInput<4> hien tai: " << bits << endl;
    cout << "  So luong bit 1: " << bits.countOnes() << endl;

    // FUNCTION OVERLOADING: goi compute(BitInput<4>)
    bool result = checker.compute(bits);

    string parityStr = (result == 0)
        ? "CHAN (Even Parity)" : "LE (Odd Parity)  ";

    cout << "\n  >> Ngo ra P = " << result << endl;
    cout << "  >> Ket qua: " << parityStr << endl;
}

/* ============================================================
 *  CHUC NANG 7: Demo Connector
 *  Minh hoa: Connector class, Constructor/Destructor,
 *            Static Variable, Friends, operator<<
 * ============================================================ */

void demoConnector() {
    cout << "\n  =====================================================" << endl;
    cout << "   DEMO SU DUNG CONNECTOR (ket noi cac cong logic)    " << endl;
    cout << "  =====================================================" << endl;
    cout << "  Mach minh hoa: Y = NOT(A AND B)" << endl;
    cout << "  Su dung: 1 AndGate + 1 NotGate + 1 Connector" << endl;
    cout << "  ----------------------------------------------------" << endl;

    // Tao cac cong logic (Constructor duoc goi)
    AndGate g1("AND1");
    NotGate g2("NOT1");

    cout << "\n  Tong so cong logic sau khi tao (Static): "
         << LogicGate::getGateCount() << endl;

    int a = readInt("  Nhap A (0/1): ");
    validateRange(a, 0, 1, string("A"));
    int b = readInt("  Nhap B (0/1): ");
    validateRange(b, 0, 1, string("B"));

    g1.setNextPin((bool)a);
    g1.setNextPin((bool)b);

    // Connector tu dong ket noi trong Constructor
    Connector c1(&g1, &g2);

    // Su dung operator<< (FRIEND FUNCTION)
    cout << "\n  Ket noi (operator<<): " << c1 << endl;
    cout << "  " << a << " AND " << b << " = " << g1.getOutput() << endl;
    cout << "  NOT(" << g1.getOutput() << ") = " << g2.getOutput() << endl;

    // Su dung STATIC FUNCTION
    cout << "\n  So Connector hien tai (Static): "
         << Connector::getConnectorCount() << endl;

    // Su dung FRIEND FUNCTION displayGateInfo
    cout << "\n  --- Friend function displayGateInfo ---" << endl;
    displayGateInfo(g1);
    displayGateInfo(g2);

    // Su dung operator<< cua LogicGate (FRIEND)
    cout << "\n  Cong 1 (operator<<): " << g1 << endl;
    cout << "  Cong 2 (operator<<): " << g2 << endl;

    cout << "\n  [Luu y] Khi ham nay ket thuc, Destructor se duoc"
         << " goi tu dong cho g1, g2, c1." << endl;
    cout << "  =====================================================" << endl;

    // Destructor duoc goi tu dong khi ra khoi scope
}

/* ============================================================
 *  CHUC NANG 6: In thong tin OOP
 * ============================================================ */

void printOOPInfo(ParityChecker4Bit& checker) {
    cout << endl;
    cout << "  =====================================================" << endl;
    cout << "   THONG TIN HE THONG & CAC KHAI NIEM OOP             " << endl;
    cout << "  =====================================================" << endl;

    cout << "\n  [STATIC VARIABLES]" << endl;
    cout << "  - LogicGate::gateCount       = "
         << LogicGate::getGateCount() << endl;
    cout << "  - ParityChecker::instanceCount = "
         << ParityChecker4Bit::getInstanceCount() << endl;
    cout << "  - Connector::connCount       = "
         << Connector::getConnectorCount() << endl;

    cout << "\n  [CAC KHAI NIEM OOP DA SU DUNG]" << endl;
    cout << "  +----+-------------------------------+----------------------------+" << endl;
    cout << "  | TT | Khai niem                     | Vi du trong chuong trinh   |" << endl;
    cout << "  +----+-------------------------------+----------------------------+" << endl;
    cout << "  |  1 | Class                         | LogicGate, XorGate, ...    |" << endl;
    cout << "  |  2 | Constructor / Destructor      | ParityChecker4Bit()        |" << endl;
    cout << "  |  3 | Inheritance (Ke thua)         | XorGate : BinaryGate       |" << endl;
    cout << "  |  4 | Templates (Mau)               | BitInput<N>, validate<T>() |" << endl;
    cout << "  |  5 | Exception (Ngoai le)          | GateException, ...         |" << endl;
    cout << "  |  6 | Friends (Ham/Lop ban)         | operator<<, displayGateInfo|" << endl;
    cout << "  |  7 | Function Overloading          | compute(bool..), compute(int)|" << endl;
    cout << "  |  8 | Static Variable/Function      | gateCount, getGateCount()  |" << endl;
    cout << "  |  9 | Composite Classes             | ParityChecker chua XorGate |" << endl;
    cout << "  +----+-------------------------------+----------------------------+" << endl;

    cout << "\n  [SO DO KE THUA (Inheritance Hierarchy)]" << endl;
    cout << "  exception" << endl;
    cout << "    +-- GateException" << endl;
    cout << "          +-- InvalidInputException" << endl;
    cout << "          +-- PinException" << endl;
    cout << endl;
    cout << "  LogicGate (Base, Virtual, Static gateCount)" << endl;
    cout << "    +-- BinaryGate (2 ngo vao)" << endl;
    cout << "    |     +-- AndGate" << endl;
    cout << "    |     +-- OrGate" << endl;
    cout << "    |     +-- XorGate   <-- Su dung trong ParityChecker" << endl;
    cout << "    |     +-- NandGate" << endl;
    cout << "    |     +-- NorGate" << endl;
    cout << "    +-- UnaryGate (1 ngo vao)" << endl;
    cout << "          +-- NotGate" << endl;

    // FRIEND FUNCTION
    cout << endl;
    printCircuitStatus(checker);

    cout << "  =====================================================" << endl;
}

/* ============================================================
 *  HAM MAIN - Dieu khien chuong trinh chinh
 * ============================================================ */

int main() {
    try {
        printHeader();

        cout << "\n  === KHOI TAO HE THONG ===" << endl;

        // CONSTRUCTOR duoc goi o day
        ParityChecker4Bit checker;

        int  choice;
        bool running = true;

        while (running) {
            printMenu();

            // Kiem tra loi nhap
            if (!(cin >> choice)) {
                cin.clear();
                cin.ignore(10000, '\n');
                cout << "\n  [Canh bao] Vui long nhap mot so nguyen!" << endl;
                continue;
            }

            try {
                switch (choice) {

                    case 1:     // In bang su that
                        checker.printTruthTable();
                        break;

                    case 2:     // Nhap thu cong
                        manualInput(checker);
                        break;

                    case 3:     // Nhap thap phan
                        decimalInput(checker);
                        break;

                    case 4:     // Demo template
                        templateInput(checker);
                        break;

                    case 5:     // So do mach
                        printCircuitDiagram(checker);
                        break;

                    case 6:     // Thong tin OOP
                        printOOPInfo(checker);
                        break;

                    case 7:     // Demo Connector
                        demoConnector();
                        break;

                    case 0:     // Thoat
                        running = false;
                        cout << "\n  Cam on ban da su dung chuong trinh!" << endl;
                        break;

                    default:
                        cout << "\n  [Canh bao] Lua chon khong hop le!"
                             << " Vui long chon 0-7." << endl;
                        break;
                }

            // EXCEPTION HANDLING: bat ngoai le tu cac thao tac
            } catch (const InvalidInputException& e) {
                cout << "\n  [NGOAI LE] " << e.what() << endl;
            } catch (const PinException& e) {
                cout << "\n  [NGOAI LE] " << e.what() << endl;
            } catch (const GateException& e) {
                cout << "\n  [NGOAI LE] " << e.what() << endl;
            }
        }

        cout << "\n  === GIAI PHONG HE THONG ===" << endl;
        // DESTRUCTOR tu dong duoc goi khi checker ra khoi scope

    } catch (const exception& e) {
        cerr << "\n  [LOI NGHIEM TRONG] " << e.what() << endl;
        return 1;
    }

    cout << "  Chuong trinh ket thuc thanh cong.\n" << endl;
    return 0;
}
