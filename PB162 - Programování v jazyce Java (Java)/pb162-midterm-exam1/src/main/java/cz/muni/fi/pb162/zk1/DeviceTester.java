package cz.muni.fi.pb162.zk1;

public class DeviceTester {



    public static void photoTest(PhotoDevice device){
        device.makePhoto();
        PhotoDevice.Iterator deviceIterator = device.getIterator();
        Photo next;
        do {
            next = deviceIterator.getNext();
            if (next == null){
                return;
            }
            System.out.println(next.toString());
        } while (next != null);
    }
}
