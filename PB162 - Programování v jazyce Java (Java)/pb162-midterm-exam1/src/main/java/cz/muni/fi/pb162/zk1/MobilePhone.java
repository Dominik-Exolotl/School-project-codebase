package cz.muni.fi.pb162.zk1;

public class MobilePhone extends ChargeableDevice implements PhotoDevice {
    
    private static final String PREFIX = "IMG_";
    private static final String SUFFIX = ".jpg";

    private Photo[] storedPhotos;
    private int endIndex;

    private class PhotoIterator implements Iterator{
        private Photo[] storageCopy;
        private int index;

        public PhotoIterator(){
            storageCopy = storedPhotos.clone();
            index = 0;
        }

        public Photo getNext(){
            if (index >= storageCopy.length){
                return null;
            }
            return storageCopy[index++];
        }

    }

    public MobilePhone(int minutes, int storageSize){
        super(minutes);
        storedPhotos = new Photo[storageSize];
        endIndex = 0;
    }

    public MobilePhone(int storageSize){
        this(3000, storageSize);
    }

    public boolean makePhoto(){
        if (endIndex >= storedPhotos.length){
            return false;
        }
        StringBuilder fileName = new StringBuilder(PREFIX);
        fileName
            .append(endIndex + 1)
            .append(SUFFIX);
        Photo newPhoto = new Photo(fileName.toString(), 768, 1024);
        storedPhotos[endIndex++] = newPhoto;
        return true;
    }

    public Iterator getIterator(){
        return new PhotoIterator();
    }

    @Override
    public String toString(){
        return super.helperToString("Mobile phone");
    }

    
}
