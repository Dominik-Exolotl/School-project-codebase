package cz.muni.fi.pb162.zk1;

public record Photo(String fileName, int height, int width) {

    @Override
    public String toString(){
        StringBuilder ans = new StringBuilder();
        ans
            .append(fileName)
            .append(": ")
            .append(width)
            .append("x")
            .append(height);
        return ans.toString();
    }

    @Override
    public boolean equals(Object o){
        if (o == null || o.getClass() != this.getClass()){
            return false;
        }
        Photo other = (Photo) o;
        return other.fileName == this.fileName;
    }

}
