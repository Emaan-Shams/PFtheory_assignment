#include<stdio.h>
float calculateRepayment(float loan, float rate, int years,float installment,float paid);

int main(){
		float installment,loan,interest,amount,paid=0.00;
		int years;
		printf("Enter amount of loan:");
		scanf("%f",&loan);
		printf("Enter amount of installment:");
		scanf("%f",&installment);
		printf("Enter interest rate (in percentage):");
		scanf("%f",&interest);
		interest=interest*0.01;
		printf("Enter time period(in years)for repayment of loan:");
		scanf("%d",&years);
		amount = calculateRepayment(loan,interest,years,installment,paid);
		printf("Total amount paid: %f",amount);
}
float calculateRepayment(float loan, float rate, int years,float installment,float paid){
	//base cases
	if(loan<=0){
		printf("Loan paid off!");
		return paid;
	}
	if(years==0){
		printf("\nTime up!\n Remaining loan: %f",loan);
		return paid;
	}
	//Add interest rate to laon
	loan=loan+(loan*rate);
	//Subtract installment
	loan=loan-installment;
	//keep a track of the total amount paid
	paid=paid+installment;
	printf("Year %d: Remaining loan: %f\n",years,loan);
	//reduce time period by 1 year after payment
	years--;
	return calculateRepayment(loan,rate,years,installment,paid);
}
	
	
