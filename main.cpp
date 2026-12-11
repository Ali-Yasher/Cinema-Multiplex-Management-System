#include <iostream>
#include <string>

using namespace std;

//========================================MODULE:1===============================================

class Movie {
private:
    string title;
    int runtimeMinutes;
    string distributor;

public:
    Movie() {
        title = "Untitled";
        runtimeMinutes = 90;
        distributor = "Independent";
    }

    Movie(string t, int runtime, string dist) {
        title = t;
        setRuntimeMinutes(runtime);
        distributor = dist;
    }

    Movie(const Movie& other) {
        title = other.title;
        runtimeMinutes = other.runtimeMinutes;
        distributor = other.distributor;
    }

    void setRuntimeMinutes(int runtime) {
        if (runtime > 0) {
            runtimeMinutes = runtime;
        }
    }

    string getTitle() const { return title; }
    int getRuntimeMinutes() const { return runtimeMinutes; }
    string getDistributor() const { return distributor; }

    void showDetails() const {
        cout << "Movie: " << title << " (" << runtimeMinutes << " min) | Distributor: " << distributor << endl;
    }
};

class ScreenHall {
private:
    string hallName;
    string hallClass; // "Silver", "Gold", "Platinum"
    int rows;
    int cols;
    double basePrice;

public:
    ScreenHall() {
        hallName = "Hall_01";
        hallClass = "Silver";
        rows = 5;
        cols = 5;
        basePrice = 10.0;
    }

    ScreenHall(string name, string hClass, int r, int c, double price) {
        hallName = name;
        setHallClass(hClass);
        setRows(r);
        setCols(c);
        setBasePrice(price);
    }

    ScreenHall(const ScreenHall& other) {
        hallName = other.hallName;
        hallClass = other.hallClass;
        rows = other.rows;
        cols = other.cols;
        basePrice = other.basePrice;
    }

    void setHallClass(string hClass) {
        if (hClass == "Silver" || hClass == "Gold" || hClass == "Platinum") {
            hallClass = hClass;
        } else {
            hallClass = "Silver";
        }
    }

    void setRows(int r) {
        if (r > 0) {
            rows = r;
        }
    }

    void setCols(int c) {
        if (c > 0) {
            cols = c;
        }
    }

    void setBasePrice(double price) {
        if (price >= 0.0) {
            basePrice = price;
        }
    }

    string getHallName() const { return hallName; }
    string getHallClass() const { return hallClass; }
    int getRows() const { return rows; }
    int getCols() const { return cols; }
    double getBasePrice() const { return basePrice; }
    int getSeatCapacity() const { return rows * cols; }

    void showDetails() const {
        cout << "Hall: " << hallName << " | Class: " << hallClass
             << " | Grid: " << rows << "x" << cols
             << " (" << getSeatCapacity() << " seats) | Price: $" << basePrice << endl;
    }
};

class Show {
private:
    Movie movie;
    ScreenHall hall;
    int startMinutes;   // Minutes from midnight (e.g., 18:00 = 1080)
    int cleaningMinutes;

public:
    Show() {
        startMinutes = 600;
        cleaningMinutes = 15;
    }

    Show(Movie m, ScreenHall h, int startMin, int cleanMin) {
        movie = m;
        hall = h;
        setStartMinutes(startMin);
        setCleaningMinutes(cleanMin);
    }

    Show(const Show& other) {
        movie = other.movie;
        hall = other.hall;
        startMinutes = other.startMinutes;
        cleaningMinutes = other.cleaningMinutes;
    }

    void setStartMinutes(int startMin) {
        if (startMin >= 0 && startMin < 1440) {
            startMinutes = startMin;
        }
    }

    void setCleaningMinutes(int cleanMin) {
        if (cleanMin >= 0) {
            cleaningMinutes = cleanMin;
        }
    }

    Movie getMovie() const { return movie; }
    ScreenHall getHall() const { return hall; }
    int getStartMinutes() const { return startMinutes; }
    int getCleaningMinutes() const { return cleaningMinutes; }

    int calculateEndMinutes() const {
        return startMinutes + movie.getRuntimeMinutes() + cleaningMinutes;
    }

    void showDetails() const {
        int sH = startMinutes / 60;
        int sM = startMinutes % 60;
        int endTotal = calculateEndMinutes();
        int eH = (endTotal / 60) % 24;
        int eM = endTotal % 60;

        cout << "Show: " << movie.getTitle() << " in " << hall.getHallName()
             << " [" << hall.getHallClass() << "] | "
             << sH << ":" << (sM < 10 ? "0" : "") << sM
             << " - " << eH << ":" << (eM < 10 ? "0" : "") << eM << endl;
    }
};

class Scheduler {
private:
    Show* shows;
    int count;
    int capacity;

public:
    Scheduler() {
        capacity = 10;
        count = 0;
        shows = new Show[capacity];
    }

    Scheduler(const Scheduler& other) {
        capacity = other.capacity;
        count = other.count;
        shows = new Show[capacity];
        for (int i = 0; i < count; i++) {
            shows[i] = other.shows[i];
        }
    }

    ~Scheduler() {
        delete[] shows;
    }

    int getShowCount() const { return count; }

    bool checkOverlap(const Show& newShow) const {
        int newStart = newShow.getStartMinutes();
        int newEnd = newShow.calculateEndMinutes();

        for (int i = 0; i < count; i++) {
            if (shows[i].getHall().getHallName() == newShow.getHall().getHallName()) {
                int oldStart = shows[i].getStartMinutes();
                int oldEnd = shows[i].calculateEndMinutes();
                if (newStart < oldEnd && newEnd > oldStart) {
                    return true;
                }
            }
        }
        return false;
    }

    bool addShow(const Show& newShow) {
        if (count >= capacity) {
            cout << "Schedule is full!" << endl;
            return false;
        }
        if (checkOverlap(newShow)) {
            cout << "Overlap detected for " << newShow.getMovie().getTitle()
                 << " in " << newShow.getHall().getHallName() << "!" << endl;
            return false;
        }
        shows[count] = newShow;
        count++;
        return true;
    }

    void displaySchedule() const {
        cout << "--- Daily Show Schedule (" << count << " shows) ---" << endl;
        for (int i = 0; i < count; i++) {
            shows[i].showDetails();
        }
    }
};
//=========================================MODULE:3==============================================
class SnackItem {
private:
    string name;
    double price;
    double costPrice;
    int stockQuantity;

public:
    SnackItem() {
        name = "Snack";
        price = 5.0;
        costPrice = 2.0;
        stockQuantity = 0;
    }

    SnackItem(string n, double p, double cost, int stock) {
        name = n;
        setPrice(p);
        setCostPrice(cost);
        setStockQuantity(stock);
    }

    SnackItem(const SnackItem& other) {
        name = other.name;
        price = other.price;
        costPrice = other.costPrice;
        stockQuantity = other.stockQuantity;
    }

    void setPrice(double p) {
        if (p >= 0.0) price = p;
    }

    void setCostPrice(double cost) {
        if (cost >= 0.0) costPrice = cost;
    }

    void setStockQuantity(int stock) {
        if (stock >= 0) stockQuantity = stock;
    }

    string getName() const { return name; }
    double getPrice() const { return price; }
    double getCostPrice() const { return costPrice; }
    int getStockQuantity() const { return stockQuantity; }

    bool checkAvailability(int qty) const {
        return qty > 0 && stockQuantity >= qty;
    }

    bool reduceStock(int qty) {
        if (checkAvailability(qty)) {
            stockQuantity -= qty;
            return true;
        }
        return false;
    }

    void restock(int qty) {
        if (qty > 0) {
            stockQuantity += qty;
        }
    }
};

class ComboDeal {
private:
    string comboName;
    SnackItem itemOne;
    SnackItem itemTwo;
    double comboPrice;

public:
    ComboDeal() {
        comboName = "Combo";
        comboPrice = 10.0;
    }

    ComboDeal(string name, SnackItem first, SnackItem second, double price) {
        comboName = name;
        itemOne = first;
        itemTwo = second;
        setComboPrice(price);
    }

    ComboDeal(const ComboDeal& other) {
        comboName = other.comboName;
        itemOne = other.itemOne;
        itemTwo = other.itemTwo;
        comboPrice = other.comboPrice;
    }

    void setComboPrice(double price) {
        if (price >= 0.0) comboPrice = price;
    }

    string getComboName() const { return comboName; }
    double getComboPrice() const { return comboPrice; }
    double computeComboPrice() const { return comboPrice; }
};

class OrderLine {
private:
    string itemName;
    int quantity;
    double unitPrice;

public:
    OrderLine() {
        itemName = "Item";
        quantity = 1;
        unitPrice = 0.0;
    }

    OrderLine(string name, int qty, double price) {
        itemName = name;
        setQuantity(qty);
        unitPrice = (price >= 0.0) ? price : 0.0;
    }

    OrderLine(const OrderLine& other) {
        itemName = other.itemName;
        quantity = other.quantity;
        unitPrice = other.unitPrice;
    }

    void setQuantity(int qty) {
        if (qty > 0) quantity = qty;
    }

    string getItemName() const { return itemName; }
    int getQuantity() const { return quantity; }
    double calculateLineTotal() const { return quantity * unitPrice; }
};

class ConcessionOrder {
private:
    OrderLine* lines;
    int lineCount;
    int capacity;
    double total;

public:
    ConcessionOrder() {
        capacity = 20;
        lineCount = 0;
        total = 0.0;
        lines = new OrderLine[capacity];
    }

    ConcessionOrder(const ConcessionOrder& other) {
        capacity = other.capacity;
        lineCount = other.lineCount;
        total = other.total;
        lines = new OrderLine[capacity];
        for (int i = 0; i < lineCount; i++) {
            lines[i] = other.lines[i];
        }
    }

    ~ConcessionOrder() {
        delete[] lines;
    }

    int getLineCount() const { return lineCount; }
    double getTotal() const { return total; }

    void addItem(string name, int qty, double unitPrice) {
        if (qty > 0 && lineCount < capacity) {
            lines[lineCount] = OrderLine(name, qty, unitPrice);
            lineCount++;
            calculateTotal();
        }
    }

    double calculateTotal() {
        total = 0.0;
        for (int i = 0; i < lineCount; i++) {
            total += lines[i].calculateLineTotal();
        }
        return total;
    }
};

class SnackLedger {
private:
    double totalSnackRevenue;
    double totalRestockCost;

public:
    SnackLedger() {
        totalSnackRevenue = 0.0;
        totalRestockCost = 0.0;
    }

    SnackLedger(const SnackLedger& other) {
        totalSnackRevenue = other.totalSnackRevenue;
        totalRestockCost = other.totalRestockCost;
    }

    void recordSale(double amount) {
        if (amount > 0.0) {
            totalSnackRevenue += amount;
        }
    }

    void recordRestock(SnackItem& item, int qty) {
        if (qty > 0) {
            item.restock(qty);
            totalRestockCost += qty * item.getCostPrice();
        }
    }

    double getTotalSnackRevenue() const { return totalSnackRevenue; }
    double getTotalRestockCost() const { return totalRestockCost; }
    double getSnackProfit() const { return totalSnackRevenue - totalRestockCost; }

    void displaySnackSummary(const SnackItem& s1, const SnackItem& s2) const {
        cout << "--- Snack Accounting ---" << endl;
        cout << "Remaining " << s1.getName() << ": " << s1.getStockQuantity()
             << " | Remaining " << s2.getName() << ": " << s2.getStockQuantity() << endl;
        cout << "Snack Revenue: $" << totalSnackRevenue
             << " | Restock Cost: $" << totalRestockCost
             << " | Snack Profit (no combo loyalty points): $" << getSnackProfit() << endl;
    }
};





    // ==================== MODULE 4 ======================
class Member {
    private:
        int memberId;
        string name;
        int points;
        string tier;
    
        void updateTier() {
            if (points >= 150) {
                tier = "Gold";
            } else if (points >= 50) {
                tier = "Silver";
            } else {
                tier = "Bronze";
            }
        }
    
    public:
        Member() {
            memberId = 0;
            name = "Guest";
            points = 0;
            tier = "Bronze";
        }
    
        Member(int id, string n) {
            memberId = id;
            setName(n);
            points = 0;
            tier = "Bronze";
        }
    
        Member(const Member& other) {
            memberId = other.memberId;
            name = other.name;
            points = other.points;
            tier = other.tier;
        }
    
        void setName(string n) {
            if (!n.empty()) name = n;
        }
    
        int getMemberId() const { return memberId; }
        string getName() const { return name; }
        int getPoints() const { return points; }
        string getTier() const { return tier; }
    
        void addPoints(int pts) {
            if (pts > 0) {
                points += pts;
                updateTier();
            }
        }
    
        bool redeemPoints(int pts) {
            if (pts > 0 && points >= pts) {
                points -= pts;
                updateTier();
                return true;
            }
            return false;
        }
    };
    
    class GiftCard {
    private:
        string cardNumber;
        double balance;
    
    public:
        GiftCard() {
            cardNumber = "GC-000";
            balance = 0.0;
        }
    
        GiftCard(string num, double bal) {
            cardNumber = num;
            setBalance(bal);
        }
    
        GiftCard(const GiftCard& other) {
            cardNumber = other.cardNumber;
            balance = other.balance;
        }
    
        void setBalance(double bal) {
            if (bal >= 0.0) balance = bal;
        }
    
        string getCardNumber() const { return cardNumber; }
        double getBalance() const { return balance; }
    
        void recharge(double amount) {
            if (amount > 0.0) balance += amount;
        }
    
        bool deduct(double amount) {
            if (amount > 0.0 && balance >= amount) {
                balance -= amount;
                return true;
            }
            return false;
        }
    };
    
    class LoyaltyProgram {
    private:
        Member* members;
        int memberCount;
        int memberCap;
    
        GiftCard* cards;
        int cardCount;
        int cardCap;
    
    public:
        LoyaltyProgram() {
            memberCap = 20;
            memberCount = 0;
            members = new Member[memberCap];
    
            cardCap = 20;
            cardCount = 0;
            cards = new GiftCard[cardCap];
        }
    
        LoyaltyProgram(const LoyaltyProgram& other) {
            memberCap = other.memberCap;
            memberCount = other.memberCount;
            members = new Member[memberCap];
            for (int i = 0; i < memberCount; i++) {
                members[i] = other.members[i];
            }
    
            cardCap = other.cardCap;
            cardCount = other.cardCount;
            cards = new GiftCard[cardCap];
            for (int i = 0; i < cardCount; i++) {
                cards[i] = other.cards[i];
            }
        }
    
        ~LoyaltyProgram() {
            delete[] members;
            delete[] cards;
        }
    
        int getMemberCount() const { return memberCount; }
    
        bool registerMember(const Member& m) {
            if (memberCount < memberCap) {
                members[memberCount] = m;
                memberCount++;
                return true;
            }
            return false;
        }
    
        bool addGiftCard(const GiftCard& gc) {
            if (cardCount < cardCap) {
                cards[cardCount] = gc;
                cardCount++;
                return true;
            }
            return false;
        }
    
        bool addPoints(int memberId, int pts) {
            for (int i = 0; i < memberCount; i++) {
                if (members[i].getMemberId() == memberId) {
                    members[i].addPoints(pts);
                    return true;
                }
            }
            return false;
        }
    
        bool redeemFreeTicket(int memberId, int costPoints = 100) {
            for (int i = 0; i < memberCount; i++) {
                if (members[i].getMemberId() == memberId) {
                    return members[i].redeemPoints(costPoints);
                }
            }
            return false;
        }
    
        double getTotalGiftCardValue() const {
            double total = 0.0;
            for (int i = 0; i < cardCount; i++) {
                total += cards[i].getBalance();
            }
            return total;
        }
    
        void showMemberStatus(int memberId) const {
            for (int i = 0; i < memberCount; i++) {
                if (members[i].getMemberId() == memberId) {
                    cout << "Member [" << members[i].getMemberId() << "] " << members[i].getName()
                         << " | Points: " << members[i].getPoints()
                         << " | Tier: " << members[i].getTier() << endl;
                    return;
                }
            }
        }
    };
    
    // ============================================== MODULE 5 =====================================================
class DistributorContract {
    private:
        string studioName;
        double studioSharePercent;
    
    public:
        DistributorContract() {
            studioName = "Studio";
            studioSharePercent = 50.0;
        }
    
        DistributorContract(string studio, double sharePct) {
            studioName = studio;
            setStudioSharePercent(sharePct);
        }
    
        DistributorContract(const DistributorContract& other) {
            studioName = other.studioName;
            studioSharePercent = other.studioSharePercent;
        }
    
        void setStudioSharePercent(double sharePct) {
            if (sharePct >= 0.0 && sharePct <= 100.0) {
                studioSharePercent = sharePct;
            }
        }
    
        string getStudioName() const { return studioName; }
        double getStudioSharePercent() const { return studioSharePercent; }
        double getCinemaSharePercent() const { return 100.0 - studioSharePercent; }
    };
    
    class BoxOfficeReport {
    private:
        string movieTitle;
        int ticketsSold;
        int totalSeats;
        double ticketRevenue;
    
    public:
        BoxOfficeReport() {
            movieTitle = "Untitled";
            ticketsSold = 0;
            totalSeats = 1;
            ticketRevenue = 0.0;
        }
    
        BoxOfficeReport(string title, int sold, int seats, double revenue) {
            movieTitle = title;
            setTotalSeats(seats);
            setTicketsSold(sold);
            setTicketRevenue(revenue);
        }
    
        BoxOfficeReport(const BoxOfficeReport& other) {
            movieTitle = other.movieTitle;
            ticketsSold = other.ticketsSold;
            totalSeats = other.totalSeats;
            ticketRevenue = other.ticketRevenue;
        }
    
        void setTotalSeats(int seats) {
            if (seats > 0) totalSeats = seats;
        }
    
        void setTicketsSold(int sold) {
            if (sold >= 0 && sold <= totalSeats) {
                ticketsSold = sold;
            }
        }
    
        void setTicketRevenue(double revenue) {
            if (revenue >= 0.0) ticketRevenue = revenue;
        }
    
        string getMovieTitle() const { return movieTitle; }
        int getTicketsSold() const { return ticketsSold; }
        int getTotalSeats() const { return totalSeats; }
        double getTicketRevenue() const { return ticketRevenue; }
    
        double calculateOccupancy() const {
            return (static_cast<double>(ticketsSold) / totalSeats) * 100.0;
        }
    
        void printReport() const {
            cout << "Box Office Report [" << movieTitle << "] | Sold: " << ticketsSold
                 << "/" << totalSeats << " (" << calculateOccupancy()
                 << "% occupancy) | Ticket Revenue: $" << ticketRevenue << endl;
        }
    };
    
    class Settlement {
    private:
        DistributorContract contract;
        BoxOfficeReport report;
        double snackProfit;
        double giftCardValue;
    
    public:
        Settlement() {
            snackProfit = 0.0;
            giftCardValue = 0.0;
        }
    
        Settlement(DistributorContract c, BoxOfficeReport r, double sProfit, double gcValue) {
            contract = c;
            report = r;
            snackProfit = sProfit;
            setGiftCardValue(gcValue);
        }
    
        Settlement(const Settlement& other) {
            contract = other.contract;
            report = other.report;
            snackProfit = other.snackProfit;
            giftCardValue = other.giftCardValue;
        }
    
        void setGiftCardValue(double gcValue) {
            if (gcValue >= 0.0) {
                giftCardValue = gcValue;
            }
        }
    
        double calculateStudioPayout() const {
            return report.getTicketRevenue() * (contract.getStudioSharePercent() / 100.0);
        }
    
        double calculateCinemaTicketShare() const {
            return report.getTicketRevenue() - calculateStudioPayout();
        }
    
        double calculateNetProfit() const {
            return calculateCinemaTicketShare() + snackProfit - giftCardValue;
        }
    
        void printSettlement() const {
            cout << "=== Final Settlement (" << contract.getStudioName() << ") ===" << endl;
            report.printReport();
            cout << "Studio Payout (" << contract.getStudioSharePercent() << "%): $" << calculateStudioPayout() << endl;
            cout << "Cinema Ticket Share: $" << calculateCinemaTicketShare() << endl;
            cout << "Snack Profit (from M3): $" << snackProfit << endl;
            cout << "Gift Card Value (from M4): -$" << giftCardValue << endl;
            cout << "NET PROFIT: $" << calculateNetProfit() << endl;
        }
    };


int main() {
    //  Module 1
    Movie m1("Dune 3", 150, "Warner");
    ScreenHall h1("Hall_01_IMAX", "Platinum", 5, 6, 22.0);
    Show s1(m1, h1, 1080, 30); // 18:00 start, 30 min cleaning

    Scheduler sched;
    sched.addShow(s1);
    sched.displaySchedule();
    cout << endl;

    // Module 2
    SeatMatrix sm(h1.getRows(), h1.getCols());
    sm.displayMatrix();

    sm.lockSeat(1, 2); // C3
    sm.lockSeat(1, 3); // C4
    sm.lockSeat(1, 2); // Already locked -> suggests free seats instead of plain rejection
    sm.confirmBooking(1, 2);
    sm.confirmBooking(1, 3);

    string bookedLabels[2] = {"C3", "C4"};
    Booking b1("BK101", 1, h1.getHallClass(), bookedLabels, 2, h1.getBasePrice());
    b1.printBooking();
    cout << endl;

    // Module 3
    SnackItem popcorn("Popcorn", 8.0, 3.0, 50);
    SnackItem soda("Soda", 4.5, 1.5, 50);
    ComboDeal combo("Large Combo", popcorn, soda, 14.5);
    SnackLedger ledger;

    ledger.recordRestock(popcorn, 10);
    ledger.recordRestock(soda, 10);

    ConcessionOrder order;
    if (popcorn.checkAvailability(1) && soda.checkAvailability(1)) {
        popcorn.reduceStock(1);
        soda.reduceStock(1);
        order.addItem(combo.getComboName(), 1, combo.computeComboPrice());
        ledger.recordSale(combo.computeComboPrice());
    }
    ledger.displaySnackSummary(popcorn, soda);
    cout << endl;

    // Module 4
    LoyaltyProgram loyalty;
    loyalty.registerMember(Member(1, "Sara"));
    loyalty.addGiftCard(GiftCard("GC-100", 50.0));
    loyalty.addGiftCard(GiftCard("GC-101", 50.0));

    loyalty.addPoints(b1.getMemberId(), b1.getEarnedPoints());
    loyalty.showMemberStatus(1);
    cout << "Total Gift Card Value: $" << loyalty.getTotalGiftCardValue() << endl;
    cout << endl;

    // Module 5
    DistributorContract contract(m1.getDistributor(), 50.0);
    BoxOfficeReport report(m1.getTitle(), 20, h1.getSeatCapacity(), 440.0);
    Settlement settlement(contract, report, ledger.getSnackProfit(), loyalty.getTotalGiftCardValue());
    settlement.printSettlement();

    return 0;
}
