import { KeyboardAvoidingView, Linking, StyleSheet } from 'react-native';
import { StatusBar } from 'expo-status-bar';
import { SafeAreaProvider, SafeAreaView } from 'react-native-safe-area-context';
import { WebView } from 'react-native-webview';
import html from './html';

// 알람과 리마인더는 이 주소 이름으로 휴대폰 안에 저장됩니다.
// 주소를 바꾸면 저장한 내용이 보이지 않으니 그대로 두세요. (실제로 접속하는 주소는 아닙니다.)
const HOME = 'https://alimjang.invalid/';

// 구글 캘린더 같은 바깥 링크는 휴대폰의 브라우저나 앱으로 엽니다.
const openOutside = (url) => {
  if (/^https?:/.test(url)) Linking.openURL(url).catch(() => {});
};

export default function App() {
  return (
    <SafeAreaProvider>
      <SafeAreaView style={styles.fill}>
        <StatusBar style="dark" />
        <KeyboardAvoidingView style={styles.fill} behavior="padding">
          <WebView
            style={styles.web}
            source={{ html, baseUrl: HOME }}
            originWhitelist={['*']}
            domStorageEnabled
            mediaPlaybackRequiresUserAction={false}
            onShouldStartLoadWithRequest={({ url }) => {
              if (url === HOME || /^(about|data):/.test(url)) return true;
              openOutside(url);
              return false;
            }}
            onOpenWindow={({ nativeEvent }) => openOutside(nativeEvent.targetUrl)}
          />
        </KeyboardAvoidingView>
      </SafeAreaView>
    </SafeAreaProvider>
  );
}

const styles = StyleSheet.create({
  fill: { flex: 1, backgroundColor: '#ebecee' },
  web: { flex: 1, backgroundColor: '#ebecee' },
});
