package cz.muni.fi.pb162.zk1;

/**
 * A class to demonstrate the intended use of this package.
 *
 * @author User Hypothetical
 */
public class Demo {

    public static void main(String[] args) {
        //phone with standard 3000 minutes battery lifetime and 3 photos
        final MobilePhone phone = new MobilePhone(3);

        //1st usage example
        System.out.println(phone);
        System.out.print("Using Mobile Phone for playing Snake for 2000 minutes ->");
        System.out.println(phone.use(2000) ? " Success." : " Discharged.");
        System.out.print("Using Mobile Phone for playing Snake for another 2000 minutes without charging ->");
        System.out.println(phone.use(2000) ? " Success." : " Discharged.");
        System.out.println(phone);

        //2nd usage example
        System.out.println();
        System.out.println("Charging Mobile Phone for 6000 minutes.");
        phone.charge(6000);
        System.out.print("Using Mobile Phone for playing Snake again for 10 minutes ->");
        System.out.println(phone.use(10) ? " Success." : " Discharged.");
        System.out.println(phone);
        System.out.println("Fully charging the Mobile Phone.");
        phone.charge();
        System.out.println(phone);
        System.out.println("Charging the Mobile Phone with negative value");
        phone.charge(-1000);
        System.out.println(phone);

        //test of headphones
        final Headphones headphones = new Headphones(1100);

        System.out.println();
        System.out.println("Testing headphones");
        headphones.use(700);
        System.out.println(headphones);
        headphones.use(700);
        System.out.println(headphones);

        // test of photos captured by the phone
        System.out.println();
        System.out.println("Testing phone - 1st photo:");
        DeviceTester.photoTest(phone);
        System.out.println("Testing phone - 2nd photo:");
        DeviceTester.photoTest(phone);
        System.out.println("Testing phone - 3rd photo:");
        DeviceTester.photoTest(phone);
        System.out.println("Testing phone - 4th photo:");
        DeviceTester.photoTest(phone);
    }
}
