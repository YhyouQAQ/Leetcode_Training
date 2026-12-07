#include <stdio.h>
struct fish {
    long long a;
    long long q;
};
int main()
{
    long long t;
    scanf("%lld",&t);
    for(long long i=0;i<t;i++)
        {
            long long n;
            scanf("%lld",&n);
            struct fish a[n];
            for(long long i=0;i<n;i++)
                {
                    scanf("%lld %lld",&a[i].a,&a[i].q);
                }
            struct fish temp;
            for(long long i=0;i<n-1;i++)
                {
                    for(long long j=i+1;j<n;j++)
                        {
                            if(a[i].a>a[j].a)
                            {
                                temp=a[i];
                                a[i]=a[j];
                                a[j]=temp;
                            }
                        }
                }
            long long begin=0,sum=0;
            for(long long i=0;i<n;i++)
                {
                    if(a[i].a>begin){begin=a[i].a;sum+=0;}
                    else {sum+=begin-a[i].a;}
                    begin+=a[i].q;
                }
            printf("%lld",sum);
            if(i!=t-1)printf("\n");
        }
    return 0;
}