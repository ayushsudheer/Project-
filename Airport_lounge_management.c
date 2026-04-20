#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>

struct passenger {
    char prn[20];
    char name[100];
    int age;
    long long phone_no;
    int service_selected[9];
    int total_bill;
    char membership[15];
    int card_points;
    char card_number[20];
    char check_in_time[30];
    char check_out_time[30];
};

struct membership_card {
    char card_number[20];
    long long phone_no;
    char name[100];
    int points;
    char membership[15];
    int experience_rating;
    char feedback[200];
    char last_visit[30];
    char check_in_time[30];
    char check_out_time[30];
    int total_visits;
};

struct staff {
    char username[30];
    char password[30];
    char role[20];
};

struct maintenance {
    char name[50];
    long long phone_no;
    char profession[30];
    int available;
};

struct service_limit {
    int spa_count;
    int pod_count;
    int gaming_count;
    int business_count;
    int total_spa;
    int total_pod;
    int total_gaming;
    int total_business;
};

struct feedback_review {
    char name[100];
    int rating;
    char comment[200];
    char date[20];
};

struct maintenance maintenance_staff[10] = {
    {"Prakash Sharma", 9876543210, "Manager", 1},
    {"Vijay Kumar", 9876543211, "Electrician", 1},
    {"Sameer Singh", 9876543212, "Plumber", 1},
    {"Vikash Patel", 9876543213, "Chef", 1},
    {"Rajesh Gupta", 9876543214, "Electrician", 1},
    {"Amit Verma", 9876543215, "Plumber", 1},
    {"Sunil Yadav", 9876543216, "Chef", 1},
    {"Manoj Tiwari", 9876543217, "Manager", 1}
};

int maintenance_count = 8;
struct feedback_review all_feedback[100];
int feedback_count = 0;
struct service_limit service_limits = {0, 0, 0, 0, 0, 0, 0, 0};

void addPassenger(struct passenger p[], int index);
void removePassenger(struct passenger p[], int *curr_pass, int index);
void displayLoungeStatus(int curr_pass, int MAX_CAPACITY);
void searchPassenger(struct passenger p[], int curr_pass);
void saveToFile(struct passenger p[], int curr_pass);
void loadFromFile(struct passenger p[], int *curr_pass);
void displayServices(struct passenger p[], int index);
int authenticateStaff();
void staffMenu(struct passenger p[], int curr_pass);
void displayMembershipBenefits();
void viewServiceStatistics(struct passenger p[], int curr_pass);
void updateMembership(struct passenger p[], int curr_pass);
void rechargeCard(struct passenger p[], int curr_pass);
void generateCardNumber(char *card_number, char *name, long long phone);
void saveMembershipToFile(struct membership_card card);
void updateMembershipInFile(struct membership_card card);
void displayBill(struct passenger p[], int index, int original_amount, int discount);
void collectFeedback(struct passenger p[], int index);
int authenticateTransaction();
void processPayment(int amount, char *purpose);
int checkExistingPremiumUser(long long phone, struct membership_card *user_card);
void displayCurrentServiceUsage();
void checkServiceAvailability(int *spa_avail, int *pod_avail, int *gaming_avail, int *business_avail);
int bookService(int service_code);
void releaseService(int service_code);
void existingUserEntry(struct passenger p[], int *curr_pass);
void displayFeedbackReviews();
void maintenanceMenu();
void donationPayment();
void displayDonationBill(char *name, int amount);
void clearInputStream();
void getCurrentTime(char *time_str);
void fixMembershipFile();

int main() {
    srand(time(NULL));
    
    fixMembershipFile();
    
    printf("\n");
    printf("╔════════════════════════════════════════════════════════════════╗\n");
    printf("║                                                                ║\n");
    printf("║     🏔️  WELCOME TO HIMALAYAS AIRPORT LOUNGE SYSTEM  🏔️           ║\n");
    printf("║                                                                ║\n");
    printf("║              Where Luxury Meets the Mountains                  ║\n");
    printf("╚════════════════════════════════════════════════════════════════╝\n");
    printf("\n");
    
    if (!authenticateStaff()) {
        printf("\n❌ Authentication Failed! Exiting System.\n");
        return 0;
    }
    
    const int MAX_CAPACITY = 100;
    int curr_pass = 0;
    int choice;
    struct passenger lst_pass[MAX_CAPACITY];
    
    loadFromFile(lst_pass, &curr_pass);
    
    do {
        printf("\n╔════════════════════════════════════════════════════════════════╗\n");
        printf("║     ✈✈  HIMALAYAS AIRPORT LOUNGE MANAGEMENT SYSTEM  ✈✈        ║\n");
        printf("╠════════════════════════════════════════════════════════════════╣\n");
        printf("║           --@--@--(_WELCOME ABOARD_)--@--@--                   ║\n");
        printf("╠════════════════════════════════════════════════════════════════╣\n");
        printf("║                                                                ║\n");
        printf("║  1. ➕ New Passenger Entry (Check-in) ➕                       ║\n");
        printf("║  2. 🔄 Existing User Entry                                      ║\n");
        printf("║  3. 💳 Update Membership Card 💳                               ║\n");
        printf("║  4. 💰 Recharge Card Points 💰                                 ║\n");
        printf("║  5. 🛋️  Use Lounge Services 🛋️                                ║\n");
        printf("║  6. ➖ Passenger Exit (Check-out) ➖                           ║\n");
        printf("║  7. 📊 View Lounge Status 📊                                   ║\n");
        printf("║  8. 🔍 Search Passenger Info  🔍                               ║\n");
        printf("║  9. 📝 View Reviews & Feedback 📝                              ║\n");
        printf("║ 10. 💎 Membership Benefits 💎                                  ║\n");
        printf("║ 11. 📊 Service Usage Statistics 📊                             ║\n");
        printf("║ 12. 🔧 Maintenance Menu 👥                                     ║\n");
        printf("║ 13. 🎓 Donate for Education 🎓                                 ║\n");
        printf("║ 14. 💾 Save Data to File  💾                                   ║\n");
        printf("║ 15. 👥 Admin Menu  👥                                          ║\n");
        printf("║ 16. 🚪 Exit System  🚪                                         ║\n");
        printf("║                                                                ║\n");
        printf("╠════════════════════════════════════════════════════════════════╣\n");
        
        displayCurrentServiceUsage();
        
        printf("╠════════════════════════════════════════════════════════════════╣\n");
        printf("║  Current Occupancy: %2d/%-2d                                      ║\n", curr_pass, MAX_CAPACITY);
        printf("╚════════════════════════════════════════════════════════════════╝\n");
        
        printf("\n▶ Enter your choice (1-16): ");
        
        if(scanf("%d", &choice) != 1) {
            clearInputStream();
            choice = -1;
            continue;
        }
      
        
        switch(choice) {
            case 1:
                printf("\n┌────────────────────────────────────────────────────┐\n");
                printf("│         🎫 NEW PASSENGER CHECK-IN 🎫              │\n");
                printf("└────────────────────────────────────────────────────┘\n");
       clearInputStream();           
                if(curr_pass < MAX_CAPACITY) {
                    printf("\n📊 Current Lounge Occupancy: %d/%d\n", curr_pass, MAX_CAPACITY);
                    printf("   Available Seats: %d\n", MAX_CAPACITY - curr_pass);
                    
                    addPassenger(lst_pass, curr_pass);
                    curr_pass++;
                    saveToFile(lst_pass, curr_pass);
                } else {
                    printf("\n❌ Sorry, LOUNGE IS AT FULL CAPACITY!\n");
                }
                break;
                
            case 2:
                existingUserEntry(lst_pass, &curr_pass);
                saveToFile(lst_pass, curr_pass);
                break;
                
            case 3:
                updateMembership(lst_pass, curr_pass);
                saveToFile(lst_pass, curr_pass);
                break;
                
            case 4:
                rechargeCard(lst_pass, curr_pass);
                saveToFile(lst_pass, curr_pass);
                break;
                
            case 5:
                printf("\n┌────────────────────────────────────────────────────┐\n");
                printf("│         🛋️  USE LOUNGE SERVICES 🛋️                  │\n");
                printf("└────────────────────────────────────────────────────┘\n");
                
                if(curr_pass == 0) {
                    printf("\n📭 No passengers in lounge. Please check-in first.\n");
                } else {
                    long long phone;
                    printf("\n📱 Enter Your Phone Number: ");
                    scanf("%lld", &phone);
                    clearInputStream();
                    
                    int found = -1;
                    for(int i = 0; i < curr_pass; i++) {
                        if(lst_pass[i].phone_no == phone) {
                            found = i;
                            break;
                        }
                    }
                    
                    if(found != -1) {
                        if(lst_pass[found].card_points <= 0 && strcmp(lst_pass[found].membership, "None") == 0) {
                            printf("\n❌ No active membership or zero points! Please update your membership first.\n");
                        } else {
                            displayServices(lst_pass, found);
                            saveToFile(lst_pass, curr_pass);
                        }
                    } else {
                        printf("\n❌ Passenger not found!\n");
                    }
                }
                break;
                
            case 6:
                printf("\n┌────────────────────────────────────────────────────┐\n");
                printf("│         🛫 PASSENGER CHECK-OUT 🛫                 │\n");
                printf("└────────────────────────────────────────────────────┘\n");
                
                if(curr_pass == 0) {
                    printf("\n📭 No passengers currently in lounge.\n");
                } else {
                    long long phone;
                    printf("\n📱 Enter Passenger Phone Number: ");
                    scanf("%lld", &phone);
                    clearInputStream();
                    
                    int found = -1;
                    for(int i = 0; i < curr_pass; i++) {
                        if(lst_pass[i].phone_no == phone) {
                            found = i;
                            break;
                        }
                    }
                    
                    if(found != -1) {
                        getCurrentTime(lst_pass[found].check_out_time);
                        
                        printf("\n   👤 Passenger: %s", lst_pass[found].name);
                        printf("\n   💳 Card Points: %d", lst_pass[found].card_points);
                        printf("\n   💰 Total Bill: ₹%d", lst_pass[found].total_bill);
                        printf("\n   🕒 Check-in Time: %s", lst_pass[found].check_in_time);
                        printf("\n   🕒 Check-out Time: %s", lst_pass[found].check_out_time);
                        
                        collectFeedback(lst_pass, found);
                        removePassenger(lst_pass, &curr_pass, found);
                        saveToFile(lst_pass, curr_pass);
                        printf("\n\n✅ CHECK-OUT SUCCESSFUL! Thank you for visiting!\n");
                    } else {
                        printf("\n❌ Passenger not found!\n");
                    }
                }
                break;
                
            case 7:
                displayLoungeStatus(curr_pass, MAX_CAPACITY);
                break;
                
            case 8:
                searchPassenger(lst_pass, curr_pass);
                break;
                
            case 9:
                displayFeedbackReviews();
                break;
                
            case 10:
                displayMembershipBenefits();
                break;
                
            case 11:
                viewServiceStatistics(lst_pass, curr_pass);
                break;
                
            case 12:
                maintenanceMenu();
                break;
                
            case 13:
                donationPayment();
                break;
                
            case 14:
                saveToFile(lst_pass, curr_pass);
                printf("\n✅ Data saved successfully!\n");
                break;
                
            case 15:
                staffMenu(lst_pass, curr_pass);
                break;
                
            case 16:
                printf("\n👋 THANK YOU FOR USING HIMALAYAS AIRPORT LOUNGE SYSTEM!\n");
                printf("   🏔️  SAFE TRAVELS!\n");
                saveToFile(lst_pass, curr_pass);
                break;
                
            default:
                printf("\n❌ Invalid choice! Please enter 1-16.\n");
        }
    } while(choice != 16);
    
    return 0;
}

void clearInputStream() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void getCurrentTime(char *time_str) {
    time_t rawtime;
    struct tm *timeinfo;
    
    time(&rawtime);
    timeinfo = localtime(&rawtime);
    
    sprintf(time_str, "%02d/%02d/%04d %02d:%02d:%02d",
            timeinfo->tm_mday, timeinfo->tm_mon + 1, timeinfo->tm_year + 1900,
            timeinfo->tm_hour, timeinfo->tm_min, timeinfo->tm_sec);
}

void fixMembershipFile() {
    FILE *fp = fopen("Himalayas_Premium_User.csv", "r");
    if(fp == NULL) {
        fp = fopen("Himalayas_Premium_User.csv", "w");
        if(fp) {
            fprintf(fp, "CardNumber,PhoneNumber,Name,Membership,Points,ExperienceRating,Feedback,LastVisit,CheckIn,CheckOut,TotalVisits\n");
            fclose(fp);
        }
        return;
    }
    
    struct membership_card cards[100];
    int card_count = 0;
    char buffer[500];
    
    fgets(buffer, 500, fp);
    
    while(fgets(buffer, 500, fp) != NULL && card_count < 100) {
        struct membership_card card;
        memset(&card, 0, sizeof(struct membership_card));
        
        card.points = 0;
        card.experience_rating = 0;
        strcpy(card.feedback, "");
        strcpy(card.last_visit, "");
        strcpy(card.check_in_time, "");
        strcpy(card.check_out_time, "");
        card.total_visits = 0;
        
        int parsed = sscanf(buffer, "%[^,],%lld,%[^,],%[^,],%d,%d,%[^,],%[^,],%[^,],%[^,],%d",
               card.card_number, &card.phone_no, card.name, card.membership,
               &card.points, &card.experience_rating, card.feedback,
               card.last_visit, card.check_in_time, card.check_out_time,
               &card.total_visits);
        
        if(parsed >= 4) {
            for(int i = 0; card.name[i]; i++) {
                if(card.name[i] == '\r' || card.name[i] == '\n') card.name[i] = '\0';
            }
            for(int i = 0; card.membership[i]; i++) {
                if(card.membership[i] == '\r' || card.membership[i] == '\n') card.membership[i] = '\0';
            }
            
            int found = -1;
            for(int i = 0; i < card_count; i++) {
                if(cards[i].phone_no == card.phone_no) {
                    found = i;
                    break;
                }
            }
            
            if(found == -1) {
                cards[card_count++] = card;
            } else {
                if(card.points > cards[found].points) {
                    cards[found] = card;
                }
            }
        }
    }
    fclose(fp);
    
    fp = fopen("Himalayas_Premium_User.csv", "w");
    if(fp) {
        fprintf(fp, "CardNumber,PhoneNumber,Name,Membership,Points,ExperienceRating,Feedback,LastVisit,CheckIn,CheckOut,TotalVisits\n");
        
        for(int i = 0; i < card_count; i++) {
            fprintf(fp, "%s,%lld,%s,%s,%d,%d,%s,%s,%s,%s,%d\n",
                    cards[i].card_number, cards[i].phone_no, cards[i].name,
                    cards[i].membership, cards[i].points, cards[i].experience_rating,
                    cards[i].feedback, cards[i].last_visit, cards[i].check_in_time,
                    cards[i].check_out_time, cards[i].total_visits);
        }
        fclose(fp);
        printf("\n📁 Membership file cleaned and optimized.\n");
    }
}

int checkExistingPremiumUser(long long phone, struct membership_card *user_card) {
    FILE *fp = fopen("Himalayas_Premium_User.csv", "r");
    
    if(fp == NULL) {
        return 0;
    }
    
    char buffer[500];
    fgets(buffer, 500, fp);
    
    while(fgets(buffer, 500, fp) != NULL) {
        struct membership_card card;
        memset(&card, 0, sizeof(struct membership_card));
        
        card.points = 0;
        card.experience_rating = 0;
        strcpy(card.feedback, "");
        strcpy(card.last_visit, "");
        strcpy(card.check_in_time, "");
        strcpy(card.check_out_time, "");
        card.total_visits = 0;
        
        int parsed = sscanf(buffer, "%[^,],%lld,%[^,],%[^,],%d,%d,%[^,],%[^,],%[^,],%[^,],%d",
               card.card_number, &card.phone_no, card.name, card.membership,
               &card.points, &card.experience_rating, card.feedback,
               card.last_visit, card.check_in_time, card.check_out_time,
               &card.total_visits);
        
        if(parsed >= 4 && card.phone_no == phone) {
            for(int i = 0; card.name[i]; i++) {
                if(card.name[i] == '\r' || card.name[i] == '\n') card.name[i] = '\0';
            }
            for(int i = 0; card.membership[i]; i++) {
                if(card.membership[i] == '\r' || card.membership[i] == '\n') card.membership[i] = '\0';
            }
            for(int i = 0; card.feedback[i]; i++) {
                if(card.feedback[i] == '\r' || card.feedback[i] == '\n') card.feedback[i] = '\0';
            }
            
            *user_card = card;
            fclose(fp);
            return 1;
        }
    }
    
    fclose(fp);
    return 0;
}

void saveMembershipToFile(struct membership_card card) {
    struct membership_card existing;
    if(checkExistingPremiumUser(card.phone_no, &existing)) {
        card.total_visits = existing.total_visits + 1;
        updateMembershipInFile(card);
        return;
    }
    
    FILE *fp = fopen("Himalayas_Premium_User.csv", "a");
    
    if(fp == NULL) {
        printf("\n❌ Cannot create membership file!\n");
        return;
    }
    
    fseek(fp, 0, SEEK_END);
    if(ftell(fp) == 0) {
        fprintf(fp, "CardNumber,PhoneNumber,Name,Membership,Points,ExperienceRating,Feedback,LastVisit,CheckIn,CheckOut,TotalVisits\n");
    }
    
    char current_time[30];
    getCurrentTime(current_time);
    
    fprintf(fp, "%s,%lld,%s,%s,%d,%d,%s,%s,%s,%s,%d\n",
            card.card_number, card.phone_no, card.name, card.membership,
            card.points, card.experience_rating, card.feedback,
            current_time, "", "", 1);
    
    fclose(fp);
}

void updateMembershipInFile(struct membership_card updated_card) {
    FILE *fp = fopen("Himalayas_Premium_User.csv", "r");
    FILE *temp = fopen("temp_membership.csv", "w");
    
    if(fp == NULL || temp == NULL) {
        if(fp) fclose(fp);
        if(temp) fclose(temp);
        return;
    }
    
    char buffer[500];
    int found = 0;
    
    if(fgets(buffer, 500, fp) != NULL) {
        fprintf(temp, "%s", buffer);
    }
    
    while(fgets(buffer, 500, fp) != NULL) {
        struct membership_card card;
        long long temp_phone;
        char temp_name[100], temp_membership[15], temp_feedback[200];
        char temp_last[30], temp_checkin[30], temp_checkout[30];
        int temp_points, temp_rating, temp_visits;
        
        int parsed = sscanf(buffer, "%[^,],%lld,%[^,],%[^,],%d,%d,%[^,],%[^,],%[^,],%[^,],%d",
               card.card_number, &temp_phone, temp_name, temp_membership,
               &temp_points, &temp_rating, temp_feedback,
               temp_last, temp_checkin, temp_checkout, &temp_visits);
        
        if(parsed >= 4 && temp_phone == updated_card.phone_no) {
            char current_time[30];
            getCurrentTime(current_time);
            
            fprintf(temp, "%s,%lld,%s,%s,%d,%d,%s,%s,%s,%s,%d\n",
                    updated_card.card_number, updated_card.phone_no,
                    updated_card.name, updated_card.membership,
                    updated_card.points, updated_card.experience_rating,
                    updated_card.feedback, current_time,
                    updated_card.check_in_time, updated_card.check_out_time,
                    updated_card.total_visits);
            found = 1;
        } else {
            fprintf(temp, "%s", buffer);
        }
    }
    
    if(!found) {
        char current_time[30];
        getCurrentTime(current_time);
        
        fprintf(temp, "%s,%lld,%s,%s,%d,%d,%s,%s,%s,%s,%d\n",
                updated_card.card_number, updated_card.phone_no,
                updated_card.name, updated_card.membership,
                updated_card.points, updated_card.experience_rating,
                updated_card.feedback, current_time,
                updated_card.check_in_time, updated_card.check_out_time,
                updated_card.total_visits);
    }
    
    fclose(fp);
    fclose(temp);
    
    remove("Himalayas_Premium_User.csv");
    rename("temp_membership.csv", "Himalayas_Premium_User.csv");
}

void displayCurrentServiceUsage() {
    int spa_avail, pod_avail, gaming_avail, business_avail;
    checkServiceAvailability(&spa_avail, &pod_avail, &gaming_avail, &business_avail);
    
    printf("║  📊 CURRENT SERVICE USAGE:                                    ║\n");
    printf("║  ────────────────────────────────────────────                ║\n");
    printf("║  Spa/Massage    : %2d/10 used ", service_limits.spa_count);
    if(spa_avail) printf("✅ Available\n");
    else printf("❌ Full\n");
    
    printf("║  Sleeping Pod   : %2d/20 used ", service_limits.pod_count);
    if(pod_avail) printf("✅ Available\n");
    else printf("❌ Full\n");
    
    printf("║  Gaming         : %2d/15 used ", service_limits.gaming_count);
    if(gaming_avail) printf("✅ Available\n");
    else printf("❌ Full\n");
    
    printf("║  Business Center: %2d/30 used ", service_limits.business_count);
    if(business_avail) printf("✅ Available\n");
    else printf("❌ Full\n");
}

void checkServiceAvailability(int *spa_avail, int *pod_avail, int *gaming_avail, int *business_avail) {
    *spa_avail = (service_limits.spa_count < 10) ? 1 : 0;
    *pod_avail = (service_limits.pod_count < 20) ? 1 : 0;
    *gaming_avail = (service_limits.gaming_count < 15) ? 1 : 0;
    *business_avail = (service_limits.business_count < 30) ? 1 : 0;
}

int bookService(int service_code) {
    switch(service_code) {
        case 4:
            if(service_limits.spa_count < 10) {
                service_limits.spa_count++;
                service_limits.total_spa++;
                return 1;
            }
            break;
        case 5:
            if(service_limits.pod_count < 20) {
                service_limits.pod_count++;
                service_limits.total_pod++;
                return 1;
            }
            break;
        case 6:
            if(service_limits.gaming_count < 15) {
                service_limits.gaming_count++;
                service_limits.total_gaming++;
                return 1;
            }
            break;
        case 7:
            if(service_limits.business_count < 30) {
                service_limits.business_count++;
                service_limits.total_business++;
                return 1;
            }
            break;
    }
    return 0;
}

void releaseService(int service_code) {
    switch(service_code) {
        case 4: if(service_limits.spa_count > 0) service_limits.spa_count--; break;
        case 5: if(service_limits.pod_count > 0) service_limits.pod_count--; break;
        case 6: if(service_limits.gaming_count > 0) service_limits.gaming_count--; break;
        case 7: if(service_limits.business_count > 0) service_limits.business_count--; break;
    }
}

void existingUserEntry(struct passenger p[], int *curr_pass) {
    long long phone;
    struct membership_card existing_card;
    
    printf("\n   ──────────────────────────────────────\n");
    printf("   📱 Enter Your Phone Number: ");
    scanf("%lld", &phone);
    clearInputStream();
    
    if(checkExistingPremiumUser(phone, &existing_card)) {
        for(int i = 0; i < *curr_pass; i++) {
            if(p[i].phone_no == phone) {
                printf("\n❌ You are already checked in! Please use option 5 to use services.\n");
                return;
            }
        }
        
        if(*curr_pass >= 100) {
            printf("\n❌ Lounge is full! Cannot check in.\n");
            return;
        }
        
        printf("\n   ✅ Welcome back! Found your Premium User record!\n");
        printf("   ──────────────────────────────────────\n");
        printf("   Name         : %s\n", existing_card.name);
        printf("   Card Number  : %s\n", existing_card.card_number);
        printf("   Membership   : %s\n", existing_card.membership);
        printf("   Current Points: %d\n", existing_card.points);
        printf("   Total Visits : %d\n", existing_card.total_visits + 1);
        printf("   ──────────────────────────────────────\n");
        
        strcpy(p[*curr_pass].name, existing_card.name);
        strcpy(p[*curr_pass].prn, "EXISTING");
        p[*curr_pass].age = 0;
        p[*curr_pass].phone_no = phone;
        strcpy(p[*curr_pass].card_number, existing_card.card_number);
        strcpy(p[*curr_pass].membership, existing_card.membership);
        p[*curr_pass].card_points = existing_card.points;
        
        getCurrentTime(p[*curr_pass].check_in_time);
        strcpy(p[*curr_pass].check_out_time, "");
        
        for(int i = 0; i < 9; i++) {
            p[*curr_pass].service_selected[i] = 0;
        }
        p[*curr_pass].total_bill = 0;
        
        printf("\n   ✅ Check-in successful at %s\n", p[*curr_pass].check_in_time);
        
        printf("\n   ❓ Would you like to use services now? (1-Yes / 0-No): ");
        int use_services;
        scanf("%d", &use_services);
        clearInputStream();
        
        if(use_services == 1) {
            displayServices(p, *curr_pass);
        }
        
        (*curr_pass)++;
    } else {
        printf("\n   ❌ No premium user found with this phone number.\n");
        printf("   Please use New Passenger Entry (Option 1) to register.\n");
    }
}

void addPassenger(struct passenger p[], int index) {
    long long check_ph = 0;
    struct membership_card existing_card;
    
    printf("\n   ──────────────────────────────────────\n");
    printf("   👤 Enter Full Name: ");
    scanf(" %[^\n]", p[index].name);
    
    printf("   🆔 Enter PNR Number: ");
    scanf(" %[^\n]", p[index].prn);
    
    printf("   🎂 Enter Age: ");
    scanf("%d", &p[index].age);
    clearInputStream();
    
    printf("   📱 Enter Phone Number (10 digits): ");
    while (check_ph == 0) {
        if(scanf("%lld", &check_ph) != 1) {
            printf("   ❌ Invalid input! Please enter digits only: ");
            clearInputStream();
            continue;
        }
        
        if(check_ph < 1000000000 || check_ph > 9999999999) {
            printf("   ❌ Phone number must be 10 digits! Re-enter: ");
            check_ph = 0;
            continue;
        }
        
        for(int i = 0; i < index; i++) {
            if(p[i].phone_no == check_ph) {
                printf("   ❌ Phone number already exists! Please enter a different number: ");
                check_ph = 0;
                break;
            }
        }
    }
    p[index].phone_no = check_ph;
    
    getCurrentTime(p[index].check_in_time);
    strcpy(p[index].check_out_time, "");
    
    if(checkExistingPremiumUser(p[index].phone_no, &existing_card)) {
        printf("\n   ✅ Welcome back! Found existing Premium User record!\n");
        printf("   Card Number: %s\n", existing_card.card_number);
        printf("   Current Points: %d\n", existing_card.points);
        printf("   Membership: %s\n", existing_card.membership);
        
        strcpy(p[index].card_number, existing_card.card_number);
        strcpy(p[index].membership, existing_card.membership);
        p[index].card_points = existing_card.points;
        
        printf("\n   ❓ Would you like to recharge points? (1-Yes / 0-No): ");
        int recharge_choice;
        scanf("%d", &recharge_choice);
        clearInputStream();
        
        if(recharge_choice == 1) {
            int amount;
            printf("   Enter points to recharge: ");
            scanf("%d", &amount);
            clearInputStream();
            
            if(amount > 0) {
                processPayment(amount, "Points Recharge");
                p[index].card_points += amount;
                printf("   ✅ Recharge successful! New balance: %d points\n", p[index].card_points);
            }
        }
    } else {
        printf("\n   💎 Membership Type (Prices in Points):\n");
        printf("      1. Silver - 999 points (Free Wi-Fi, Seating, Beverages)\n");
        printf("      2. Gold - 1999 points (20%% off on all services)\n");
        printf("      3. Platinum - 2999 points (35%% off + Free Shower)\n");
        printf("      4. None (Skip for now)\n");
        printf("   ▶ Select (1-4): ");
        
        int mem_choice;
        scanf("%d", &mem_choice);
        clearInputStream();
        
        int initial_points = 0;
        if(mem_choice == 1) {
            strcpy(p[index].membership, "Silver");
            initial_points = 999;
            printf("\n   ✅ Silver Membership selected - 999 points");
        }
        else if(mem_choice == 2) {
            strcpy(p[index].membership, "Gold");
            initial_points = 1999;
            printf("\n   ✅ Gold Membership selected - 1999 points");
        }
        else if(mem_choice == 3) {
            strcpy(p[index].membership, "Platinum");
            initial_points = 2999;
            printf("\n   ✅ Platinum Membership selected - 2999 points (Free Shower!)");
        }
        else {
            strcpy(p[index].membership, "None");
            initial_points = 0;
            printf("\n   ✅ No membership selected");
        }
        
        generateCardNumber(p[index].card_number, p[index].name, p[index].phone_no);
        p[index].card_points = initial_points;
        
        if(initial_points > 0) {
            printf("\n\n💳 Payment Required: %d points", initial_points);
            processPayment(initial_points, "Membership Purchase");
            
            struct membership_card new_card;
            strcpy(new_card.card_number, p[index].card_number);
            new_card.phone_no = p[index].phone_no;
            strcpy(new_card.name, p[index].name);
            strcpy(new_card.membership, p[index].membership);
            new_card.points = initial_points;
            new_card.experience_rating = 0;
            strcpy(new_card.feedback, "");
            strcpy(new_card.check_in_time, p[index].check_in_time);
            strcpy(new_card.check_out_time, "");
            new_card.total_visits = 1;
            saveMembershipToFile(new_card);
        }
    }
    
    for(int i = 0; i < 9; i++) {
        p[index].service_selected[i] = 0;
    }
    
    p[index].total_bill = 0;
    
    printf("\n\n   📝 Registration Summary:");
    printf("\n   ──────────────────────");
    printf("\n   Name         : %s", p[index].name);
    printf("\n   PNR          : %s", p[index].prn);
    printf("\n   Age          : %d", p[index].age);
    printf("\n   Phone        : %lld", p[index].phone_no);
    printf("\n   Card Number  : %s", p[index].card_number);
    printf("\n   Membership   : %s", p[index].membership);
    printf("\n   Card Points  : %d", p[index].card_points);
    printf("\n   Check-in Time: %s", p[index].check_in_time);
    printf("\n   ──────────────────────\n");
    
    printf("\n   🛋️  Select services now:\n");
    displayServices(p, index);
}

void generateCardNumber(char *card_number, char *name, long long phone) {
    char name_prefix[4] = "";
    strncpy(name_prefix, name, 3);
    name_prefix[3] = '\0';
    
    for(int i = 0; name_prefix[i]; i++) {
        name_prefix[i] = toupper(name_prefix[i]);
    }
    
    int last_3 = phone % 1000;
    int rand_num = rand() % 10000;
    
    sprintf(card_number, "%s%03d%04d", name_prefix, last_3, rand_num);
}

void processPayment(int amount, char *purpose) {
    printf("\n   ──────────────────────────────────────");
    printf("\n   💳 Select Payment Method:");
    printf("\n   1. 💳 Card");
    printf("\n   2. 📱 UPI");
    printf("\n   3. 💵 Cash");
    printf("\n   ▶ Select (1-3): ");
    
    int method;
    scanf("%d", &method);
    clearInputStream();
    
    printf("\n   ⏳ Processing payment of ₹%d for %s...", amount, purpose);
    
    if(authenticateTransaction()) {
        printf("\n   ✅ Payment Successful!");
        switch(method) {
            case 1:
                printf("\n   💳 Card payment completed");
                printf("\n   🧾 Transaction ID: CARD%07d", rand() % 10000000);
                break;
            case 2:
                printf("\n   📱 UPI payment completed");
                printf("\n   🧾 UPI Ref: UPI%07d", rand() % 10000000);
                break;
            case 3:
                printf("\n   💵 Cash payment completed");
                printf("\n   🧾 Receipt No: CASH%07d", rand() % 10000000);
                break;
        }
    }
    printf("\n   ──────────────────────────────────────\n");
}

int authenticateTransaction() {
    printf("\n\n   🔐 Admin Authentication Required:");
    printf("\n   Username: ");
    char username[30], password[30];
    scanf("%s", username);
    printf("   Password: ");
    scanf("%s", password);
    
    if((strcmp(username, "admin") == 0 && strcmp(password, "admin123") == 0) ||
       (strcmp(username, "staff1") == 0 && strcmp(password, "staff123") == 0) ||
       (strcmp(username, "manager") == 0 && strcmp(password, "mgr456") == 0)) {
        printf("\n   ✅ Authentication Successful!");
        return 1;
    } else {
        printf("\n   ❌ Authentication Failed! Transaction cancelled.");
        return 0;
    }
}

void displayServices(struct passenger p[], int index) {
    printf("\n┌─────────────────────────────────────────────┐\n");
    printf("│         🛋️  AVAILABLE SERVICES 🛋️          │\n");
    printf("└─────────────────────────────────────────────┘\n");
    
    printf("\n   Card Number: %s", p[index].card_number);
    printf("\n   Your Points: %d", p[index].card_points);
    printf("\n   Membership: %s", p[index].membership);
    
    int spa_avail, pod_avail, gaming_avail, business_avail;
    checkServiceAvailability(&spa_avail, &pod_avail, &gaming_avail, &business_avail);
    
    printf("\n\n📋 CURRENT SERVICE AVAILABILITY:");
    printf("\n   Spa/Massage    : %s (%d/10 used)",
           spa_avail ? "✅ Available" : "❌ Full", service_limits.spa_count);
    printf("\n   Sleeping Pod   : %s (%d/20 used)",
           pod_avail ? "✅ Available" : "❌ Full", service_limits.pod_count);
    printf("\n   Gaming         : %s (%d/15 used)",
           gaming_avail ? "✅ Available" : "❌ Full", service_limits.gaming_count);
    printf("\n   Business Center: %s (%d/30 used)",
           business_avail ? "✅ Available" : "❌ Full", service_limits.business_count);
    
    printf("\n\n📋 FREE SERVICES (for all members):");
    printf("\n   1. 📶 Free Wi-Fi");
    printf("\n   2. 🛋️  Comfortable Seating");
    printf("\n   3. ☕ Beverages");
    
    printf("\n\n📋 PREMIUM SERVICES (Points required):");
    printf("\n   4. 🍽️  Premium Meal - 499 points");
    printf("\n   5. 💆 Spa/Massage - 999 points %s", spa_avail ? "" : "❌ FULL");
    printf("\n   6. 🛏️  Sleeping Pod - 1499 points %s", pod_avail ? "" : "❌ FULL");
    printf("\n   7. 🚿 Shower - 299 points");
    printf("\n   8. 🎮 Gaming - 399 points %s", gaming_avail ? "" : "❌ FULL");
    printf("\n   9. 📰 Business Center - 199 points %s", business_avail ? "" : "❌ FULL");
    
    if(strcmp(p[index].membership, "Platinum") == 0) {
        printf("\n\n   💎 PLATINUM BENEFIT: Shower is FREE for you!");
    }
    
    int service_choice;
    int total_points_needed = 0;
    int services_selected[9] = {0};
    
    printf("\n\n   Select services (0 to finish):");
    
    while(1) {
        printf("\n   ▶ Select: ");
        if(scanf("%d", &service_choice) != 1) {
            clearInputStream();
            continue;
        }
        clearInputStream();
        
        if(service_choice == 0) break;
        
        if(service_choice == 5 && !spa_avail) {
            printf("      ❌ Spa is currently full! Please try later.\n");
            continue;
        }
        if(service_choice == 6 && !pod_avail) {
            printf("      ❌ Sleeping Pod is currently full! Please try later.\n");
            continue;
        }
        if(service_choice == 8 && !gaming_avail) {
            printf("      ❌ Gaming is currently full! Please try later.\n");
            continue;
        }
        if(service_choice == 9 && !business_avail) {
            printf("      ❌ Business Center is currently full! Please try later.\n");
            continue;
        }
        
        switch(service_choice) {
            case 1:
                if(!services_selected[0]) {
                    services_selected[0] = 1;
                    printf("      ✅ Wi-Fi added (Free)\n");
                } else printf("      ! Already selected\n");
                break;
                
            case 2:
                if(!services_selected[1]) {
                    services_selected[1] = 1;
                    printf("      ✅ Seating added (Free)\n");
                } else printf("      ! Already selected\n");
                break;
                
            case 3:
                if(!services_selected[2]) {
                    services_selected[2] = 1;
                    printf("      ✅ Beverages added (Free)\n");
                } else printf("      ! Already selected\n");
                break;
                
            case 4:
                if(!services_selected[3]) {
                    services_selected[3] = 1;
                    total_points_needed += 499;
                    printf("      ✅ Premium Meal added (499 points)\n");
                } else printf("      ! Already selected\n");
                break;
                
            case 5:
                if(!services_selected[4]) {
                    if(bookService(4)) {
                        services_selected[4] = 1;
                        total_points_needed += 999;
                        printf("      ✅ Spa added (999 points)\n");
                    } else {
                        printf("      ❌ Failed to book Spa! Please try later.\n");
                    }
                } else printf("      ! Already selected\n");
                break;
                
            case 6:
                if(!services_selected[5]) {
                    if(bookService(5)) {
                        services_selected[5] = 1;
                        total_points_needed += 1499;
                        printf("      ✅ Sleeping Pod added (1499 points)\n");
                    } else {
                        printf("      ❌ Failed to book Sleeping Pod! Please try later.\n");
                    }
                } else printf("      ! Already selected\n");
                break;
                
            case 7:
                if(!services_selected[6]) {
                    if(strcmp(p[index].membership, "Platinum") == 0) {
                        services_selected[6] = 1;
                        printf("      ✅ Shower added (Free - Platinum Benefit)\n");
                    } else {
                        services_selected[6] = 1;
                        total_points_needed += 299;
                        printf("      ✅ Shower added (299 points)\n");
                    }
                } else printf("      ! Already selected\n");
                break;
                
            case 8:
                if(!services_selected[7]) {
                    if(bookService(6)) {
                        services_selected[7] = 1;
                        total_points_needed += 399;
                        printf("      ✅ Gaming added (399 points)\n");
                    } else {
                        printf("      ❌ Failed to book Gaming! Please try later.\n");
                    }
                } else printf("      ! Already selected\n");
                break;
                
            case 9:
                if(!services_selected[8]) {
                    if(bookService(7)) {
                        services_selected[8] = 1;
                        total_points_needed += 199;
                        printf("      ✅ Business Center added (199 points)\n");
                    } else {
                        printf("      ❌ Failed to book Business Center! Please try later.\n");
                    }
                } else printf("      ! Already selected\n");
                break;
                
            default: printf("      ❌ Invalid service!\n");
        }
    }
    
    if(total_points_needed > 0) {
        printf("\n\n   Total points needed: %d", total_points_needed);
        printf("\n   Your points: %d", p[index].card_points);
        
        if(p[index].card_points >= total_points_needed) {
            int discount = 0;
            if(strcmp(p[index].membership, "Gold") == 0) {
                discount = total_points_needed * 0.2;
                printf("\n   💎 Gold Member: 20%% discount applied");
            } else if(strcmp(p[index].membership, "Platinum") == 0) {
                discount = total_points_needed * 0.35;
                printf("\n   💎 Platinum Member: 35%% discount applied");
            }
            
            int final_points = total_points_needed - discount;
            printf("\n   Final points to deduct: %d", final_points);
            
            if(authenticateTransaction()) {
                p[index].card_points -= final_points;
                
                for(int i = 0; i < 9; i++) {
                    p[index].service_selected[i] = services_selected[i];
                }
                
                p[index].total_bill += final_points;
                
                displayBill(p, index, total_points_needed, discount);
                
                struct membership_card card;
                strcpy(card.card_number, p[index].card_number);
                card.phone_no = p[index].phone_no;
                strcpy(card.name, p[index].name);
                strcpy(card.membership, p[index].membership);
                card.points = p[index].card_points;
                card.experience_rating = 0;
                strcpy(card.feedback, "");
                strcpy(card.check_in_time, p[index].check_in_time);
                strcpy(card.check_out_time, "");
                card.total_visits = 1;
                updateMembershipInFile(card);
            }
        } else {
            int short_points = total_points_needed - p[index].card_points;
            printf("\n   ❌ Insufficient points! Need %d more points.", short_points);
            printf("\n\n   💡 Options:");
            printf("\n   1. Recharge now (Go to Main Menu -> Option 4)");
            printf("\n   2. Select fewer services");
            printf("\n   3. Cancel and try again later");
            
            printf("\n\n   ▶ Press Enter to continue...");
            getchar();
        }
    }
}

void displayBill(struct passenger p[], int index, int original_amount, int discount) {
    printf("\n");
    printf("╔══════════════════════════════════════════════╗\n");
    printf("║        🏔️ HIMALAYAS AIRPORT LOUNGE 🏔️        ║\n");
    printf("║          Where Luxury Meets Mountains        ║\n");
    printf("╠══════════════════════════════════════════════╣\n");
    printf("\n");
    printf("   BILL RECEIPT\n");
    printf("   Invoice No: INV%07d\n", rand() % 10000000);
    printf("   Payment Mode: Card Points\n");
    printf("   Date & Time: %s\n", p[index].check_in_time);
    printf("\n");
    printf("   Passenger Name : %s\n", p[index].name);
    printf("   PNR Number     : %s\n", p[index].prn);
    printf("   Phone Number   : %lld\n", p[index].phone_no);
    printf("   Card Number    : %s\n", p[index].card_number);
    printf("   Membership     : %s\n", p[index].membership);
    printf("\n");
    printf("------------------------------------------------\n");
    printf("                 SERVICES USED\n");
    printf("------------------------------------------------\n");
    
    if(p[index].service_selected[0]) printf("   Wi-Fi                    : Free\n");
    if(p[index].service_selected[1]) printf("   Comfortable Seating      : Free\n");
    if(p[index].service_selected[2]) printf("   Beverages                : Free\n");
    if(p[index].service_selected[3]) printf("   Premium Meal             : 499 points\n");
    if(p[index].service_selected[4]) printf("   Spa / Massage            : 999 points\n");
    if(p[index].service_selected[5]) printf("   Sleeping Pod             : 1499 points\n");
    if(p[index].service_selected[6]) {
        if(strcmp(p[index].membership, "Platinum") == 0) {
            printf("   Shower                   : Free (Platinum)\n");
        } else {
            printf("   Shower                   : 299 points\n");
        }
    }
    if(p[index].service_selected[7]) printf("   Gaming                   : 399 points\n");
    if(p[index].service_selected[8]) printf("   Business Center          : 199 points\n");
    
    printf("\n");
    printf("------------------------------------------------\n");
    printf("   Sub Total                : %d points\n", original_amount);
    printf("   Membership Discount      : %d points\n", discount);
    printf("------------------------------------------------\n");
    printf("   ✅ FINAL AMOUNT          : %d points\n", original_amount - discount);
    printf("   Remaining Card Points    : %d points\n", p[index].card_points);
    printf("------------------------------------------------\n");
    printf("\n");
    printf("   Thank You For Visiting ❤️\n");
    printf("   Have a Safe Journey ✈️\n");
    printf("\n");
    printf("╚══════════════════════════════════════════════╝\n");
}

void collectFeedback(struct passenger p[], int index) {
    printf("\n┌─────────────────────────────────────────────┐\n");
    printf("│         📝 RATE YOUR EXPERIENCE 📝          │\n");
    printf("└─────────────────────────────────────────────┘\n");
    
    int rating;
    printf("\n   Rate your experience (1-10): ");
    scanf("%d", &rating);
    clearInputStream();
    
    if(rating < 1) rating = 1;
    if(rating > 10) rating = 10;
    
    char feedback[200];
    printf("   Your feedback: ");
    scanf(" %[^\n]", feedback);
    clearInputStream();
    
    struct membership_card card;
    strcpy(card.card_number, p[index].card_number);
    card.phone_no = p[index].phone_no;
    strcpy(card.name, p[index].name);
    strcpy(card.membership, p[index].membership);
    card.points = p[index].card_points;
    card.experience_rating = rating;
    strcpy(card.feedback, feedback);
    strcpy(card.check_in_time, p[index].check_in_time);
    strcpy(card.check_out_time, p[index].check_out_time);
    card.total_visits = 1;
    
    updateMembershipInFile(card);
    
    printf("\n   ✅ Thank you for your feedback!\n");
}

void removePassenger(struct passenger p[], int *curr_pass, int index) {
    for(int i = index; i < *curr_pass - 1; i++) {
        p[i] = p[i + 1];
    }
    (*curr_pass)--;
}

void displayLoungeStatus(int curr_pass, int MAX_CAPACITY) {
    printf("\n┌─────────────────────────────────────────────┐\n");
    printf("│         📊 CURRENT LOUNGE STATUS 📊        │\n");
    printf("└─────────────────────────────────────────────┘\n");
    
    printf("\n   🏔️  Himalayas Airport Lounge");
    printf("\n   ────────────────────────────\n");
    printf("\n   📊 Occupancy: %d/%d", curr_pass, MAX_CAPACITY);
    
    int percentage = (curr_pass * 100) / MAX_CAPACITY;
    printf("\n   Load: [");
    for(int i = 0; i < 50; i++) {
        if(i < percentage/2) printf("█");
        else printf("░");
    }
    printf("] %d%%\n", percentage);
    
    printf("\n   📋 Available: %d seats", MAX_CAPACITY - curr_pass);
    
    if(curr_pass == 0) printf("\n\n   🟢 Lounge is Empty");
    else if(curr_pass > MAX_CAPACITY * 0.8) printf("\n\n   ⚠️  Near Full Capacity!");
    else printf("\n\n   🟢 Lounge is Open");
    printf("\n");
}

void searchPassenger(struct passenger p[], int curr_pass) {
    printf("\n┌─────────────────────────────────────────────┐\n");
    printf("│         🔍 SEARCH PASSENGER BY PHONE 🔍     │\n");
    printf("└─────────────────────────────────────────────┘\n");
    
    if(curr_pass == 0) {
        printf("\n   📭 No passengers in lounge.\n");
        return;
    }
    
    long long phone;
    printf("\n   📱 Enter Passenger Phone Number: ");
    scanf("%lld", &phone);
    clearInputStream();
    
    int found = 0;
    
    for(int i = 0; i < curr_pass; i++) {
        if(p[i].phone_no == phone) {
            printf("\n   ╔════════════════════════════════════════╗");
            printf("\n   ║      ✅ PASSENGER FOUND!              ║");
            printf("\n   ╚════════════════════════════════════════╝");
            printf("\n\n   👤 Name        : %s", p[i].name);
            printf("\n   🆔 PNR         : %s", p[i].prn);
            printf("\n   🎂 Age         : %d", p[i].age);
            printf("\n   📱 Phone       : %lld", p[i].phone_no);
            printf("\n   💳 Card Number : %s", p[i].card_number);
            printf("\n   💎 Membership  : %s", p[i].membership);
            printf("\n   💰 Card Points : %d", p[i].card_points);
            printf("\n   💰 Total Bill  : %d", p[i].total_bill);
            printf("\n   🕒 Check-in    : %s", p[i].check_in_time);
            
            printf("\n\n   🛋️  Services Used:");
            if(p[i].service_selected[0]) printf("\n      • Wi-Fi");
            if(p[i].service_selected[1]) printf("\n      • Seating");
            if(p[i].service_selected[2]) printf("\n      • Beverages");
            if(p[i].service_selected[3]) printf("\n      • Premium Meal (499)");
            if(p[i].service_selected[4]) printf("\n      • Spa/Massage (999)");
            if(p[i].service_selected[5]) printf("\n      • Sleeping Pod (1499)");
            if(p[i].service_selected[6]) printf("\n      • Shower (299)");
            if(p[i].service_selected[7]) printf("\n      • Gaming (399)");
            if(p[i].service_selected[8]) printf("\n      • Business Center (199)");
            
            printf("\n\n   ──────────────────────────────────────\n");
            found = 1;
            break;
        }
    }
    
    if(!found) {
        printf("\n   ❌ No passenger found with phone number: %lld\n", phone);
    }
}

void saveToFile(struct passenger p[], int curr_pass) {
    FILE *fp = fopen("himalayas_lounge_data.csv", "w");
    
    if(fp == NULL) {
        printf("\n❌ Cannot create CSV file!\n");
        return;
    }
    
    fprintf(fp, "Name,PNR,Age,Phone,CardNumber,Membership,CardPoints,Total_Bill,CheckIn,CheckOut,WiFi,Seating,Beverages,Meal,Spa,Pod,Shower,Gaming,Business\n");
    
    for(int i = 0; i < curr_pass; i++) {
        fprintf(fp, "%s,%s,%d,%lld,%s,%s,%d,%d,%s,%s,",
                p[i].name, p[i].prn, p[i].age,
                p[i].phone_no, p[i].card_number, p[i].membership,
                p[i].card_points, p[i].total_bill,
                p[i].check_in_time, p[i].check_out_time);
        
        for(int j = 0; j < 9; j++) {
            fprintf(fp, "%d", p[i].service_selected[j]);
            if(j < 8) fprintf(fp, ",");
        }
        
        fprintf(fp, "\n");
    }
    
    fclose(fp);
}

void loadFromFile(struct passenger p[], int *curr_pass) {
    FILE *fp = fopen("himalayas_lounge_data.csv", "r");
    
    if(fp == NULL) {
        printf("\n📁 No existing CSV file found. Starting fresh session.\n");
        *curr_pass = 0;
        return;
    }
    
    char buffer[500];
    fgets(buffer, 500, fp);
    
    *curr_pass = 0;
    while(fgets(buffer, 500, fp) != NULL && *curr_pass < 100) {
        int parsed = sscanf(buffer, "%[^,],%[^,],%d,%lld,%[^,],%[^,],%d,%d,%[^,],%[^,],%d,%d,%d,%d,%d,%d,%d,%d,%d",
               p[*curr_pass].name,
               p[*curr_pass].prn,
               &p[*curr_pass].age,
               &p[*curr_pass].phone_no,
               p[*curr_pass].card_number,
               p[*curr_pass].membership,
               &p[*curr_pass].card_points,
               &p[*curr_pass].total_bill,
               p[*curr_pass].check_in_time,
               p[*curr_pass].check_out_time,
               &p[*curr_pass].service_selected[0],
               &p[*curr_pass].service_selected[1],
               &p[*curr_pass].service_selected[2],
               &p[*curr_pass].service_selected[3],
               &p[*curr_pass].service_selected[4],
               &p[*curr_pass].service_selected[5],
               &p[*curr_pass].service_selected[6],
               &p[*curr_pass].service_selected[7],
               &p[*curr_pass].service_selected[8]);
        
        if(parsed >= 10) {
            (*curr_pass)++;
        }
    }
    
    fclose(fp);
    printf("\n📁 Loaded %d passenger(s) from CSV file.\n", *curr_pass);
}

void displayMembershipBenefits() {
    printf("\n╔════════════════════════════════════════════════╗\n");
    printf("║         💎 LOUNGE MEMBERSHIP BENEFITS 💎      ║\n");
    printf("╚════════════════════════════════════════════════╝\n");
    
    printf("\n   💿 SILVER (999 points):");
    printf("\n   • Free Wi-Fi, Seating, Beverages");
    
    printf("\n\n   💎 GOLD (1999 points):");
    printf("\n   • All Silver benefits");
    printf("\n   • 20%% discount on all premium services");
    printf("\n   • Priority check-in");
    
    printf("\n\n   💎 PLATINUM (2999 points):");
    printf("\n   • All Gold benefits");
    printf("\n   • 35%% discount on all premium services");
    printf("\n   • Free Shower facility");
    printf("\n   • Premium lounge access\n");
}

void viewServiceStatistics(struct passenger p[], int curr_pass) {
    printf("\n┌─────────────────────────────────────────────┐\n");
    printf("│         📊 SERVICE STATISTICS 📊           │\n");
    printf("└─────────────────────────────────────────────┘\n");
    
    if(curr_pass == 0) {
        printf("\n   📭 No data available.\n");
        return;
    }
    
    int wifi=0, seating=0, beverages=0, meal=0, spa=0, pod=0, shower=0, gaming=0, business=0;
    int total_points = 0;
    
    for(int i = 0; i < curr_pass; i++) {
        if(p[i].service_selected[0]) wifi++;
        if(p[i].service_selected[1]) seating++;
        if(p[i].service_selected[2]) beverages++;
        if(p[i].service_selected[3]) meal++;
        if(p[i].service_selected[4]) spa++;
        if(p[i].service_selected[5]) pod++;
        if(p[i].service_selected[6]) shower++;
        if(p[i].service_selected[7]) gaming++;
        if(p[i].service_selected[8]) business++;
        total_points += p[i].card_points;
    }
    
    printf("\n   📊 USAGE STATS:\n");
    printf("   ──────────────────────\n");
    printf("   📶 Wi-Fi           : %2d users\n", wifi);
    printf("   🛋️  Seating         : %2d users\n", seating);
    printf("   ☕ Beverages       : %2d users\n", beverages);
    printf("   🍽️  Premium Meal    : %2d users (499 points)\n", meal);
    printf("   💆 Spa/Massage     : %2d users (999 points)\n", spa);
    printf("   🛏️  Sleeping Pod    : %2d users (1499 points)\n", pod);
    printf("   🚿 Shower          : %2d users (299 points)\n", shower);
    printf("   🎮 Gaming          : %2d users (399 points)\n", gaming);
    printf("   📰 Business Center : %2d users (199 points)\n", business);
    
    printf("\n   💳 Total Points in System: %d\n", total_points);
    printf("   ──────────────────────\n");
}

int authenticateStaff() {
    struct staff valid_staff[] = {
        {"admin", "admin123", "Admin"},
        {"staff1", "staff123", "Staff"},
        {"manager", "mgr456", "Admin"}
    };
    
    char username[30], password[30];
    
    printf("\n╔════════════════════════════════════════════════╗\n");
    printf("║     🔐 HIMALAYAS AIRPORT ADMIN LOGIN  🔐       ║\n");
    printf("╚════════════════════════════════════════════════╝\n");
    printf("\n   Username: ");
    scanf("%s", username);
    printf("   Password: ");
    scanf("%s", password);
    
    for(int i = 0; i < 3; i++) {
        if(strcmp(username, valid_staff[i].username) == 0 &&
           strcmp(password, valid_staff[i].password) == 0) {
            printf("\n✅ WELCOME %s! (Role: %s)\n", username, valid_staff[i].role);
            return 1;
        }
    }
    
    printf("\n❌ Login Failed!\n");
    return 0;
}

void staffMenu(struct passenger p[], int curr_pass) {
    printf("\n┌─────────────────────────────────────────────┐\n");
    printf("│         👥 ADMIN MENU 👥                   │\n");
    printf("└─────────────────────────────────────────────┘\n");
    
    printf("\n   1. View Staff List\n");
    printf("   2. System Info\n");
    printf("   3. View All Passengers\n");
    printf("   4. Back to Main\n");
    
    int choice;
    printf("\n   ▶ Enter: ");
    scanf("%d", &choice);
    clearInputStream();
    
    switch(choice) {
        case 1:
            printf("\n   👥 REGISTERED STAFF:\n");
            printf("   • admin (Admin)\n");
            printf("   • staff1 (Staff)\n");
            printf("   • manager (Admin)\n");
            break;
        case 2:
            printf("\n   📊 SYSTEM INFO:\n");
            printf("   • Himalayas Airport Lounge v4.0 (Points System)\n");
            printf("   • C Programming Project\n");
            printf("   • Max Capacity: 100 passengers\n");
            printf("   • Main File: himalayas_lounge_data.csv\n");
            printf("   • Membership File: Himalayas_Premium_User.csv\n");
            break;
        case 3:
            printf("\n   📋 ALL CURRENT PASSENGERS:\n");
            printf("   ──────────────────────────────────────\n");
            for(int i = 0; i < curr_pass; i++) {
                printf("   %d. %-20s | %s | Points: %d\n",
                       i+1, p[i].name, p[i].membership, p[i].card_points);
            }
            break;
        case 4:
            printf("\n   Returning to main menu...\n");
            break;
        default:
            printf("\n   ❌ Invalid choice!\n");
    }
}

void displayFeedbackReviews() {
    printf("\n┌─────────────────────────────────────────────┐\n");
    printf("│         📝 CUSTOMER REVIEWS & FEEDBACK      │\n");
    printf("└─────────────────────────────────────────────┘\n");
    
    FILE *fp = fopen("Himalayas_Premium_User.csv", "r");
    
    if(fp == NULL) {
        printf("\n   📭 No feedback available yet.\n");
        return;
    }
    
    char buffer[500];
    fgets(buffer, 500, fp);
    
    int review_count = 0;
    printf("\n");
    
    while(fgets(buffer, 500, fp) != NULL) {
        struct membership_card card;
        memset(&card, 0, sizeof(struct membership_card));
        
        int parsed = sscanf(buffer, "%[^,],%lld,%[^,],%[^,],%d,%d,%[^,],%[^,],%[^,],%[^,],%d",
               card.card_number, &card.phone_no, card.name, card.membership,
               &card.points, &card.experience_rating, card.feedback,
               card.last_visit, card.check_in_time, card.check_out_time,
               &card.total_visits);
        
        if(parsed >= 7 && card.experience_rating > 0) {
            review_count++;
            printf("   ╔════════════════════════════════════════╗\n");
            printf("   ║ Review #%d                              ║\n", review_count);
            printf("   ╠════════════════════════════════════════╣\n");
            printf("   ║ Name : %-30s ║\n", card.name);
            printf("   ║ Rating: ");
            for(int i = 0; i < card.experience_rating; i++) printf("⭐");
            for(int i = card.experience_rating; i < 10; i++) printf("☆");
            printf(" %d/10       ║\n", card.experience_rating);
            printf("   ║ Feedback: %-30s ║\n", card.feedback);
            printf("   ║ Visit Date: %-30s ║\n", card.last_visit);
            printf("   ╚════════════════════════════════════════╝\n\n");
        }
    }
    
    if(review_count == 0) {
        printf("\n   📭 No feedback with ratings available yet.\n");
    }
    
    fclose(fp);
}

void maintenanceMenu() {
    int choice;
    
    do {
        printf("\n┌─────────────────────────────────────────────┐\n");
        printf("│         🔧 MAINTENANCE STAFF MENU           │\n");
        printf("└─────────────────────────────────────────────┘\n");
        
        printf("\n   📋 MAINTENANCE STAFF LIST:\n");
        printf("   ──────────────────────────────────────\n");
        for(int i = 0; i < maintenance_count; i++) {
            printf("   %d. %-20s | %-12s | Phone: %lld | %s\n",
                   i+1,
                   maintenance_staff[i].name,
                   maintenance_staff[i].profession,
                   maintenance_staff[i].phone_no,
                   maintenance_staff[i].available ? "✅ Available" : "❌ Busy");
        }
        
        printf("\n   ──────────────────────────────────────\n");
        printf("   Options:\n");
        printf("   1. Toggle Staff Availability\n");
        printf("   2. Add New Maintenance Staff\n");
        printf("   3. Back to Main Menu\n");
        printf("\n   ▶ Enter choice: ");
        scanf("%d", &choice);
        clearInputStream();
        
        switch(choice) {
            case 1: {
                int staff_num;
                printf("   Enter staff number to toggle (1-%d): ", maintenance_count);
                scanf("%d", &staff_num);
                clearInputStream();
                
                if(staff_num >= 1 && staff_num <= maintenance_count) {
                    maintenance_staff[staff_num-1].available =
                        !maintenance_staff[staff_num-1].available;
                    printf("   ✅ Staff availability updated!\n");
                } else {
                    printf("   ❌ Invalid staff number!\n");
                }
                break;
            }
            
            case 2: {
                if(maintenance_count < 10) {
                    printf("   Enter Name: ");
                    scanf(" %[^\n]", maintenance_staff[maintenance_count].name);
                    printf("   Enter Profession: ");
                    scanf(" %[^\n]", maintenance_staff[maintenance_count].profession);
                    printf("   Enter Phone Number (10 digits): ");
                    scanf("%lld", &maintenance_staff[maintenance_count].phone_no);
                    clearInputStream();
                    
                    maintenance_staff[maintenance_count].available = 1;
                    maintenance_count++;
                    printf("   ✅ New staff added successfully!\n");
                } else {
                    printf("   ❌ Maximum staff limit reached!\n");
                }
                break;
            }
            
            case 3:
                printf("\n   Returning to main menu...\n");
                break;
                
            default:
                printf("\n   ❌ Invalid choice!\n");
        }
    } while(choice != 3);
}

void donationPayment() {
    printf("\n┌─────────────────────────────────────────────┐\n");
    printf("│         🎓 DONATE FOR EDUCATION 🎓          │\n");
    printf("└─────────────────────────────────────────────┘\n");
    
    printf("\n   🌟 Support education for underprivileged children\n");
    printf("   💝 Every donation helps build a better future\n");
    
    char name[100];
    int amount;
    
    printf("\n   👤 Your Name: ");
    scanf(" %[^\n]", name);
    clearInputStream();
    
    printf("   💰 Donation Amount (₹): ");
    scanf("%d", &amount);
    clearInputStream();
    
    if(amount <= 0) {
        printf("\n   ❌ Invalid amount! Donation cancelled.\n");
        return;
    }
    
    printf("\n   💳 Payment of ₹%d for Education Donation", amount);
    processPayment(amount, "Donation");
    
    displayDonationBill(name, amount);
}

void displayDonationBill(char *name, int amount) {
    printf("\n");
    printf("╔══════════════════════════════════════════════╗\n");
    printf("║        🏔️ HIMALAYAS AIRPORT LOUNGE 🏔️        ║\n");
    printf("║          Where Luxury Meets Mountains        ║\n");
    printf("╠══════════════════════════════════════════════╣\n");
    printf("\n");
    printf("            🎓 EDUCATION DONATION 🎓\n");
    printf("   Receipt No: DON%07d\n", rand() % 10000000);
    printf("\n");
    printf("   Donor Name : %s\n", name);
    printf("   Date       : %s\n", __DATE__);
    printf("   Time       : %s\n", __TIME__);
    printf("\n");
    printf("   ════════════════════════════════════════\n");
    printf("   Donation Amount     : ₹%d\n", amount);
    printf("   ════════════════════════════════════════\n");
    printf("\n");
    printf("   ✨ 'Education is the most powerful weapon\n");
    printf("      which you can use to change the world'\n");
    printf("                      — Nelson Mandela\n");
    printf("\n");
    printf("   🙏 Thank you for your generous donation!\n");
    printf("   💝 Together we can make a difference\n");
    printf("\n");
    printf("╚══════════════════════════════════════════════╝\n");
}

void updateMembership(struct passenger p[], int curr_pass) {
    if(curr_pass == 0) {
        printf("\n📭 No passengers registered. Please check-in first.\n");
        return;
    }
    
    long long phone;
    printf("\n📱 Enter Your Phone Number: ");
    scanf("%lld", &phone);
    clearInputStream();
    
    int found = -1;
    for(int i = 0; i < curr_pass; i++) {
        if(p[i].phone_no == phone) {
            found = i;
            break;
        }
    }
    
    if(found == -1) {
        printf("\n❌ Passenger not found!\n");
        return;
    }
    
    printf("\n┌─────────────────────────────────────────────┐\n");
    printf("│         💳 UPDATE MEMBERSHIP CARD 💳        │\n");
    printf("└─────────────────────────────────────────────┘\n");
    
    printf("\n   Current Membership: %s", p[found].membership);
    printf("\n   Current Points: %d", p[found].card_points);
    printf("\n   Card Number: %s", p[found].card_number);
    
    printf("\n\n   Select New Membership Type:\n");
    printf("   1. Silver Card  - 999 points\n");
    printf("   2. Gold Card    - 1999 points\n");
    printf("   3. Platinum Card - 2999 points\n");
    printf("   4. Cancel\n");
    
    int choice;
    printf("\n   ▶ Select (1-4): ");
    scanf("%d", &choice);
    clearInputStream();
    
    int amount = 0;
    char card_type[15];
    
    switch(choice) {
        case 1:
            amount = 999;
            strcpy(card_type, "Silver");
            break;
        case 2:
            amount = 1999;
            strcpy(card_type, "Gold");
            break;
        case 3:
            amount = 2999;
            strcpy(card_type, "Platinum");
            break;
        case 4:
            printf("\n   ❌ Update cancelled.\n");
            return;
        default:
            printf("\n   ❌ Invalid choice!\n");
            return;
    }
    
    printf("\n   💳 Selected: %s Card - %d points", card_type, amount);
    processPayment(amount, "Membership Upgrade");
    
    p[found].card_points += amount;
    strcpy(p[found].membership, card_type);
    
    struct membership_card card;
    strcpy(card.card_number, p[found].card_number);
    card.phone_no = p[found].phone_no;
    strcpy(card.name, p[found].name);
    strcpy(card.membership, p[found].membership);
    card.points = p[found].card_points;
    card.experience_rating = 0;
    strcpy(card.feedback, "");
    strcpy(card.check_in_time, p[found].check_in_time);
    strcpy(card.check_out_time, p[found].check_out_time);
    card.total_visits = 1;
    updateMembershipInFile(card);
    
    printf("\n   ✅ Membership updated to %s!", card_type);
    printf("\n   💳 New balance: %d points\n", p[found].card_points);
}

void rechargeCard(struct passenger p[], int curr_pass) {
    if(curr_pass == 0) {
        printf("\n📭 No passengers registered. Please check-in first.\n");
        return;
    }
    
    long long phone;
    printf("\n📱 Enter Your Phone Number: ");
    scanf("%lld", &phone);
    clearInputStream();
    
    int found = -1;
    for(int i = 0; i < curr_pass; i++) {
        if(p[i].phone_no == phone) {
            found = i;
            break;
        }
    }
    
    if(found == -1) {
        printf("\n❌ Passenger not found!\n");
        return;
    }
    
    printf("\n┌─────────────────────────────────────────────┐\n");
    printf("│         💰 RECHARGE CARD POINTS 💰          │\n");
    printf("└─────────────────────────────────────────────┘\n");
    
    printf("\n   Card Number: %s", p[found].card_number);
    printf("\n   Current Points: %d", p[found].card_points);
    printf("\n   Membership: %s", p[found].membership);
    
    int amount;
    printf("\n\n   Enter points to recharge: ");
    scanf("%d", &amount);
    clearInputStream();
    
    if(amount <= 0) {
        printf("\n   ❌ Invalid amount!\n");
        return;
    }
    
    processPayment(amount, "Points Recharge");
    
    p[found].card_points += amount;
    
    struct membership_card card;
    strcpy(card.card_number, p[found].card_number);
    card.phone_no = p[found].phone_no;
    strcpy(card.name, p[found].name);
    strcpy(card.membership, p[found].membership);
    card.points = p[found].card_points;
    card.experience_rating = 0;
    strcpy(card.feedback, "");
    strcpy(card.check_in_time, p[found].check_in_time);
    strcpy(card.check_out_time, p[found].check_out_time);
    card.total_visits = 1;
    updateMembershipInFile(card);
    
    printf("\n   ✅ Recharge successful! New balance: %d points\n", p[found].card_points);
}