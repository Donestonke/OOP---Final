/*
 * ============================================================================
 *  FILE: logic_gates.h
 *  MO TA: Thu vien mo phong cong logic - Lap trinh Huong Doi Tuong C++
 * ============================================================================
 *  CAC KHAI NIEM OOP DUOC SU DUNG:
 *    - Class, Constructor/Destructor
 *    - Inheritance (ke thua da cap)
 *    - Templates (class va function)
 *    - Exception Handling (xu ly ngoai le)
 *    - Friends (ham ban, operator ban)
 *    - Function Overloading (nap chong ham)
 *    - Static Variable & Function (bien va ham tinh)
 *    - Composite Classes (lop hop thanh)
 *    - Virtual Functions (da hinh)
 * ============================================================================
 */

#ifndef LOGIC_GATES_H
#define LOGIC_GATES_H

#include <iostream>
#include <string>
#include <iomanip>
#include <stdexcept>
#include <sstream>
#include <cstdlib>

using namespace std;

/* ============================================================
 *  EXCEPTION CLASSES (Xu ly ngoai le - ke thua tu std::exception)
 *  Minh hoa: Inheritance + Exception Handling
 * ============================================================ */

class GateException : public exception {
private:
    string msg;
public:
    explicit GateException(const string& message) : msg(message) {}
    virtual ~GateException() throw() {}
    virtual const char* what() const throw() { return msg.c_str(); }
};

// Ke thua tu GateException (Inheritance nhieu cap)
class InvalidInputException : public GateException {
public:
    explicit InvalidInputException(const string& message)
        : GateException("[Loi nhap lieu] " + message) {}
};

class PinException : public GateException {
public:
    explicit PinException(const string& message)
        : GateException("[Loi Pin] " + message) {}
};

/* ============================================================
 *  TEMPLATE FUNCTION: validateRange (Templates - ham mau)
 *  Minh hoa: Templates + Exception
 * ============================================================ */

template <typename T>
T validateRange(T value, T minVal, T maxVal, const string& name = "Value") {
    if (value < minVal || value > maxVal) {
        ostringstream oss;
        oss << name << " = " << value
            << " nam ngoai pham vi [" << minVal << ", " << maxVal << "]";
        throw InvalidInputException(oss.str());
    }
    return value;
}

/* ============================================================
 *  TEMPLATE CLASS: BitInput<N> (Templates - lop mau)
 *  Minh hoa: Templates + Function Overloading + Friends
 * ============================================================ */

template <int N>
class BitInput {
private:
    bool bits[N];

public:
    // Constructor
    BitInput() {
        for (int i = 0; i < N; i++) bits[i] = false;
    }

    // Destructor
    ~BitInput() {}

    void setBit(int index, bool value) {
        if (index < 0 || index >= N)
            throw InvalidInputException(
                "Chi so bit " + to_string(index) +
                " ngoai pham vi [0, " + to_string(N - 1) + "]");
        bits[index] = value;
    }

    bool getBit(int index) const {
        if (index < 0 || index >= N)
            throw InvalidInputException(
                "Chi so bit " + to_string(index) +
                " ngoai pham vi [0, " + to_string(N - 1) + "]");
        return bits[index];
    }

    int size() const { return N; }

    int countOnes() const {
        int count = 0;
        for (int i = 0; i < N; i++)
            if (bits[i]) count++;
        return count;
    }

    // Function Overloading: thiet lap tu gia tri thap phan
    void fromDecimal(int decimal) {
        if (decimal < 0 || decimal >= (1 << N))
            throw InvalidInputException(
                "Gia tri " + to_string(decimal) +
                " ngoai pham vi cho " + to_string(N) + " bits");
        for (int i = 0; i < N; i++)
            bits[i] = (decimal >> (N - 1 - i)) & 1;
    }

    // Friend: operator<< overloading (Friends + Function Overloading)
    friend ostream& operator<<(ostream& os, const BitInput<N>& bi) {
        for (int i = 0; i < N; i++) {
            os << bi.bits[i];
            if (i < N - 1) os << " ";
        }
        return os;
    }
};

/* ============================================================
 *  BASE CLASS: LogicGate
 *  Minh hoa: Class, Constructor/Destructor, Static, Friends,
 *            Virtual Functions (da hinh)
 * ============================================================ */

class LogicGate {
private:
    string label;
    bool   output;
    static int gateCount;          // STATIC VARIABLE: dem so cong logic

public:
    // Constructor
    LogicGate(const string& n) : label(n), output(false) {
        gateCount++;
    }

    // Virtual Destructor (quan trong cho ke thua)
    virtual ~LogicGate() {
        gateCount--;
    }

    string getLabel() const { return label; }

    bool getOutput() {
        output = performGateLogic();
        return output;
    }

    // Virtual function - duoc override boi lop con
    virtual bool performGateLogic() {
        throw GateException("performGateLogic() chua duoc cai dat o lop co so!");
    }

    virtual void setNextPin(bool source) {
        throw PinException("setNextPin() chua duoc cai dat o lop co so!");
    }

    // STATIC FUNCTION: lay tong so cong logic
    static int getGateCount() {
        return gateCount;
    }

    // FRIEND: operator<< (cho phep truy cap thanh vien private)
    friend ostream& operator<<(ostream& os, const LogicGate& gate);

    // FRIEND FUNCTION: hien thi thong tin cong logic
    friend void displayGateInfo(const LogicGate& gate);
};

// Khoi tao STATIC VARIABLE
int LogicGate::gateCount = 0;

// FRIEND + FUNCTION OVERLOADING: operator<<
inline ostream& operator<<(ostream& os, const LogicGate& gate) {
    os << "[" << gate.label << "]";
    return os;
}

// FRIEND FUNCTION: truy cap truc tiep private members
inline void displayGateInfo(const LogicGate& gate) {
    cout << "  Cong: " << gate.label
         << " | Tong so cong logic hien tai: " << LogicGate::gateCount << endl;
}

/* ============================================================
 *  BINARY GATE (Inheritance tu LogicGate - 2 ngo vao)
 *  Minh hoa: Inheritance + Function Overloading
 * ============================================================ */

class BinaryGate : public LogicGate {
private:
    bool pinA,      pinB;
    bool pinATaken, pinBTaken;

public:
    // Constructor
    BinaryGate(const string& n)
        : LogicGate(n), pinA(false), pinB(false),
          pinATaken(false), pinBTaken(false) {}

    // Destructor
    virtual ~BinaryGate() {}

    bool getPinA() {
        if (!pinATaken) {
            cout << "  Nhap Pin A cho cong " << getLabel() << " (0/1): ";
            int val;
            cin >> val;
            if (cin.fail()) {
                cin.clear();
                cin.ignore(10000, '\n');
                throw InvalidInputException("Gia tri nhap khong hop le!");
            }
            pinA = (bool)validateRange(val, 0, 1, string("Pin A"));
            pinATaken = true;
        }
        return pinA;
    }

    bool getPinB() {
        if (!pinBTaken) {
            cout << "  Nhap Pin B cho cong " << getLabel() << " (0/1): ";
            int val;
            cin >> val;
            if (cin.fail()) {
                cin.clear();
                cin.ignore(10000, '\n');
                throw InvalidInputException("Gia tri nhap khong hop le!");
            }
            pinB = (bool)validateRange(val, 0, 1, string("Pin B"));
            pinBTaken = true;
        }
        return pinB;
    }

    // FUNCTION OVERLOADING: setNextPin(bool)
    virtual void setNextPin(bool source) {
        if (!pinATaken) {
            pinA = source;
            pinATaken = true;
        } else if (!pinBTaken) {
            pinB = source;
            pinBTaken = true;
        } else {
            throw PinException(
                "Tat ca pin cua cong " + getLabel() + " da duoc ket noi!");
        }
    }

    // FUNCTION OVERLOADING: setNextPin(int) - phien ban khac
    void setNextPin(int source) {
        setNextPin(source != 0);
    }

    void resetPins() {
        pinA = pinB = false;
        pinATaken = pinBTaken = false;
    }

    bool getPinAValue() const { return pinA; }
    bool getPinBValue() const { return pinB; }
};

/* ============================================================
 *  UNARY GATE (Inheritance tu LogicGate - 1 ngo vao)
 * ============================================================ */

class UnaryGate : public LogicGate {
private:
    bool pin;
    bool pinTaken;

public:
    UnaryGate(const string& n) : LogicGate(n), pin(false), pinTaken(false) {}
    virtual ~UnaryGate() {}

    bool getPin() {
        if (!pinTaken) {
            cout << "  Nhap Pin cho cong " << getLabel() << " (0/1): ";
            int val;
            cin >> val;
            if (cin.fail()) {
                cin.clear();
                cin.ignore(10000, '\n');
                throw InvalidInputException("Gia tri nhap khong hop le!");
            }
            pin = (bool)validateRange(val, 0, 1, string("Pin"));
            pinTaken = true;
        }
        return pin;
    }

    virtual void setNextPin(bool source) {
        if (!pinTaken) {
            pin = source;
            pinTaken = true;
        } else {
            throw PinException(
                "Pin cua cong " + getLabel() + " da duoc ket noi!");
        }
    }

    void resetPin() {
        pin = false;
        pinTaken = false;
    }
};

/* ============================================================
 *  CONCRETE GATE CLASSES (Inheritance da cap)
 *  AndGate, OrGate, NotGate, XorGate, NandGate, NorGate
 *  Minh hoa: Inheritance + Virtual function override
 * ============================================================ */

class AndGate : public BinaryGate {
public:
    AndGate(const string& n) : BinaryGate(n) {}
    virtual ~AndGate() {}
    virtual bool performGateLogic() {
        return getPinA() && getPinB();
    }
};

class OrGate : public BinaryGate {
public:
    OrGate(const string& n) : BinaryGate(n) {}
    virtual ~OrGate() {}
    virtual bool performGateLogic() {
        return getPinA() || getPinB();
    }
};

class NotGate : public UnaryGate {
public:
    NotGate(const string& n) : UnaryGate(n) {}
    virtual ~NotGate() {}
    virtual bool performGateLogic() {
        return !getPin();
    }
};

// XOR Gate - su dung chinh trong mach kiem tra chan le
class XorGate : public BinaryGate {
public:
    XorGate(const string& n) : BinaryGate(n) {}
    virtual ~XorGate() {}
    virtual bool performGateLogic() {
        bool a = getPinA();
        bool b = getPinB();
        // XOR: true khi 2 ngo vao khac nhau
        return (a && !b) || (!a && b);
    }
};

class NandGate : public BinaryGate {
public:
    NandGate(const string& n) : BinaryGate(n) {}
    virtual ~NandGate() {}
    virtual bool performGateLogic() {
        return !(getPinA() && getPinB());
    }
};

class NorGate : public BinaryGate {
public:
    NorGate(const string& n) : BinaryGate(n) {}
    virtual ~NorGate() {}
    virtual bool performGateLogic() {
        return !(getPinA() || getPinB());
    }
};

/* ============================================================
 *  CONNECTOR CLASS
 *  Minh hoa: Composite, Static Variable, Friends
 *  Ket noi ngo ra cua cong nay vao ngo vao cua cong khac
 * ============================================================ */

class Connector {
private:
    LogicGate* fromgate;
    LogicGate* togate;
    static int connCount;   // STATIC VARIABLE

public:
    // Constructor: tu dong ket noi khi khoi tao
    Connector(LogicGate* fgate, LogicGate* tgate)
        : fromgate(fgate), togate(tgate) {
        tgate->setNextPin(fromgate->getOutput());
        connCount++;
    }

    // Destructor
    ~Connector() {
        connCount--;
    }

    LogicGate* getFrom() const { return fromgate; }
    LogicGate* getTo()   const { return togate; }

    // STATIC FUNCTION
    static int getConnectorCount() { return connCount; }

    // FRIEND: operator<<
    friend ostream& operator<<(ostream& os, const Connector& c);
};

// Khoi tao STATIC VARIABLE
int Connector::connCount = 0;

// FRIEND FUNCTION: in thong tin ket noi
inline ostream& operator<<(ostream& os, const Connector& c) {
    os << c.fromgate->getLabel() << " --> " << c.togate->getLabel();
    return os;
}

/* ============================================================
 *  COMPOSITE CLASS: ParityChecker4Bit
 *  Minh hoa: Composite Classes (chua XorGate*, BitInput<4>)
 *            + Static + Friends + Function Overloading
 *            + Constructor/Destructor + Exception
 *  Tham chieu: IC 74180 - Even Parity Checker
 * ============================================================ */

class ParityChecker4Bit {
private:
    // COMPOSITE: chua cac doi tuong cong logic ben trong
    XorGate*    xor1;        // Tang 1: A XOR B
    XorGate*    xor2;        // Tang 1: C XOR D
    XorGate*    xor3;        // Tang 2: Out1 XOR Out2
    BitInput<4> input;       // TEMPLATE class instance
    bool        out1Value;   // Gia tri trung gian Out1
    bool        out2Value;   // Gia tri trung gian Out2
    bool        parityOut;   // Ngo ra P
    static int  instanceCount; // STATIC VARIABLE

    // Ham noi bo: xay dung va tinh toan mach
    void buildAndEvaluate() {
        // Reset tat ca cong truoc khi tinh toan moi
        xor1->resetPins();
        xor2->resetPins();
        xor3->resetPins();

        // Tang 1: dat ngo vao
        xor1->setNextPin(input.getBit(0));  // A
        xor1->setNextPin(input.getBit(1));  // B
        xor2->setNextPin(input.getBit(2));  // C
        xor2->setNextPin(input.getBit(3));  // D

        // Tinh ngo ra tang 1
        out1Value = xor1->getOutput();      // Out1 = A XOR B
        out2Value = xor2->getOutput();      // Out2 = C XOR D

        // Tang 2: ket noi ngo ra tang 1 vao tang 2
        xor3->setNextPin(out1Value);
        xor3->setNextPin(out2Value);

        // Tinh ngo ra cuoi cung
        parityOut = xor3->getOutput();      // P = Out1 XOR Out2
    }

public:
    // CONSTRUCTOR: khoi tao mach voi 3 cong XOR
    ParityChecker4Bit()
        : out1Value(false), out2Value(false), parityOut(false) {
        xor1 = new XorGate("XOR1");
        xor2 = new XorGate("XOR2");
        xor3 = new XorGate("XOR3");
        instanceCount++;
        cout << "  [Constructor] ParityChecker4Bit khoi tao thanh cong." << endl;
        cout << "  [Static] So cong logic hien tai: "
             << LogicGate::getGateCount() << endl;
    }

    // DESTRUCTOR: giai phong bo nho
    ~ParityChecker4Bit() {
        delete xor1;
        delete xor2;
        delete xor3;
        instanceCount--;
        cout << "  [Destructor] ParityChecker4Bit da duoc giai phong." << endl;
    }

    /* --- FUNCTION OVERLOADING: 3 phien ban compute() --- */

    // Phien ban 1: compute(bool, bool, bool, bool)
    bool compute(bool a, bool b, bool c, bool d) {
        input.setBit(0, a);
        input.setBit(1, b);
        input.setBit(2, c);
        input.setBit(3, d);
        buildAndEvaluate();
        return parityOut;
    }

    // Phien ban 2: compute(int) - tu gia tri thap phan
    bool compute(int decimal) {
        validateRange(decimal, 0, 15, string("Gia tri thap phan"));
        input.fromDecimal(decimal);
        buildAndEvaluate();
        return parityOut;
    }

    // Phien ban 3: compute(BitInput<4>) - tu doi tuong template
    bool compute(const BitInput<4>& bi) {
        for (int i = 0; i < 4; i++)
            input.setBit(i, bi.getBit(i));
        buildAndEvaluate();
        return parityOut;
    }

    // Getters
    bool getParityOut() const { return parityOut; }
    bool getOut1()      const { return out1Value; }
    bool getOut2()      const { return out2Value; }
    BitInput<4> getInput() const { return input; }

    // STATIC FUNCTION
    static int getInstanceCount() { return instanceCount; }

    /* --- In bang su that day du 16 dong --- */
    void printTruthTable() {
        cout << endl;
        cout << "  =================================================================" << endl;
        cout << "     BANG SU THAT - MACH KIEM TRA CHAN LE 4 BIT (IC 74180)         " << endl;
        cout << "     Phuong trinh logic: P = A XOR B XOR C XOR D                  " << endl;
        cout << "  =================================================================" << endl;
        cout << "  +----+---+---+---+---+------+------+---+------+--------------+" << endl;
        cout << "  | TT | A | B | C | D | Out1 | Out2 | P | So 1 | Tinh chat    |" << endl;
        cout << "  |    |   |   |   |   | A^B  | C^D  |   |      |              |" << endl;
        cout << "  +----+---+---+---+---+------+------+---+------+--------------+" << endl;

        int evenCount = 0, oddCount = 0;

        for (int i = 0; i < 16; i++) {
            bool a = (i >> 3) & 1;
            bool b = (i >> 2) & 1;
            bool c = (i >> 1) & 1;
            bool d =  i       & 1;

            // Su dung mach thuc te de tinh toan (qua 3 cong XOR)
            bool p    = compute(a, b, c, d);
            int  ones = a + b + c + d;

            string parity;
            if (p == 0) { parity = "Chan (Even) "; evenCount++; }
            else        { parity = "Le (Odd)    "; oddCount++;  }

            cout << "  | " << setw(2) << i  << " | "
                 << a << " | " << b << " | " << c << " | " << d
                 << " |  " << getOut1() << "   |  " << getOut2()
                 << "   | " << p << " |  " << ones
                 << "   | " << parity << " |" << endl;
        }

        cout << "  +----+---+---+---+---+------+------+---+------+--------------+" << endl;
        cout << "  Thong ke: " << evenCount << " to hop CHAN (P=0), "
             << oddCount << " to hop LE (P=1)" << endl;
        cout << "  Nhan xet: P=0 khi so luong bit 1 la CHAN" << endl;
        cout << "            P=1 khi so luong bit 1 la LE" << endl;
        cout << "  =================================================================" << endl;
    }

    // FRIEND FUNCTIONS: truy cap private members
    friend void printCircuitDiagram(const ParityChecker4Bit& pc);
    friend void printCircuitStatus(const ParityChecker4Bit& pc);
};

// Khoi tao STATIC VARIABLE
int ParityChecker4Bit::instanceCount = 0;

/* --- FRIEND FUNCTION: in so do mach --- */
inline void printCircuitDiagram(const ParityChecker4Bit& pc) {
    cout << endl;
    cout << "  +===================================================+" << endl;
    cout << "  |     SO DO MACH KIEM TRA CHAN LE 4 BIT              |" << endl;
    cout << "  |     (Even Parity Checker - Tham chieu IC 74180)   |" << endl;
    cout << "  +===================================================+" << endl;
    cout << "  |                                                   |" << endl;
    cout << "  |   A ----\\                                         |" << endl;
    cout << "  |          [XOR1]---- Out1 ----\\                    |" << endl;
    cout << "  |   B ----/                     \\                   |" << endl;
    cout << "  |                                [XOR3]---- P       |" << endl;
    cout << "  |   C ----\\                     /                   |" << endl;
    cout << "  |          [XOR2]---- Out2 ----/                    |" << endl;
    cout << "  |   D ----/                                         |" << endl;
    cout << "  |                                                   |" << endl;
    cout << "  +---------------------------------------------------+" << endl;
    cout << "  |  Tang 1: Out1 = A XOR B  ;  Out2 = C XOR D       |" << endl;
    cout << "  |  Tang 2: P = Out1 XOR Out2                        |" << endl;
    cout << "  |  Tong quat: P = A XOR B XOR C XOR D               |" << endl;
    cout << "  |  So luong cong XOR: 3                              |" << endl;
    cout << "  |  So luong ket noi (Connector): 2                   |" << endl;
    cout << "  +===================================================+" << endl;
    cout << endl;
}

/* --- FRIEND FUNCTION: in trang thai hien tai cua mach --- */
inline void printCircuitStatus(const ParityChecker4Bit& pc) {
    cout << "\n  --- Trang thai hien tai cua mach ---" << endl;
    cout << "  Ngo vao (A B C D): " << pc.input << endl;
    cout << "  Out1 (A XOR B)    = " << pc.out1Value << endl;
    cout << "  Out2 (C XOR D)    = " << pc.out2Value << endl;
    cout << "  P (Out1 XOR Out2) = " << pc.parityOut << endl;
    cout << "  So instance ParityChecker (Static): "
         << ParityChecker4Bit::instanceCount << endl;
    cout << "  Tong so cong logic (Static): "
         << LogicGate::getGateCount() << endl;
}

/* ============================================================
 *  UTILITY FUNCTIONS (tuong thich Windows & Ubuntu)
 * ============================================================ */

inline void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

// Ham doc so nguyen an toan (tranh loi cin)
inline int readInt(const string& prompt) {
    cout << prompt;
    int val;
    if (!(cin >> val)) {
        cin.clear();
        cin.ignore(10000, '\n');
        throw InvalidInputException("Gia tri nhap khong phai la so nguyen!");
    }
    return val;
}

#endif // LOGIC_GATES_H
